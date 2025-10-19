#ifdef _WIN32

#include "WindowsPortScanner.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <windows.h>
#include <tlhelp32.h>
#include <stdexcept>
#include <algorithm>

#pragma comment(lib, "iphlpapi.lib")
#pragma comment(lib, "ws2_32.lib")

WindowsPortScanner::WindowsPortScanner() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        throw std::runtime_error("Failed to initialize Winsock");
    }
}

WindowsPortScanner::~WindowsPortScanner() {
    WSACleanup();
}

std::vector<PortInfo> WindowsPortScanner::scanPorts(const ScanOptions& options) {
    std::vector<PortInfo> results;
    
    if (options.protocol == Protocol::TCP || options.protocol == Protocol::ALL) {
        auto tcpPorts = scanTcpPorts();
        results.insert(results.end(), tcpPorts.begin(), tcpPorts.end());
    }
    
    if (options.protocol == Protocol::UDP || options.protocol == Protocol::ALL) {
        auto udpPorts = scanUdpPorts();
        results.insert(results.end(), udpPorts.begin(), udpPorts.end());
    }
    
    // Apply filters
    std::vector<PortInfo> filtered;
    for (const auto& port : results) {
        bool include = true;
        
        // Port range filter
        if (port.localPort < options.portRangeStart || port.localPort > options.portRangeEnd) {
            include = false;
        }
        
        // PID filter
        if (options.filterPid != 0 && port.pid != options.filterPid) {
            include = false;
        }
        
        if (include) {
            filtered.push_back(port);
        }
    }
    
    return filtered;
}

std::vector<PortInfo> WindowsPortScanner::scanTcpPorts() {
    std::vector<PortInfo> ports;
    DWORD size = 0;
    
    // Get required buffer size
    GetExtendedTcpTable(nullptr, &size, FALSE, AF_INET, TCP_TABLE_OWNER_PID_ALL, 0);
    
    std::vector<BYTE> buffer(size);
    PMIB_TCPTABLE_OWNER_PID tcpTable = reinterpret_cast<PMIB_TCPTABLE_OWNER_PID>(buffer.data());
    
    if (GetExtendedTcpTable(tcpTable, &size, FALSE, AF_INET, TCP_TABLE_OWNER_PID_ALL, 0) == NO_ERROR) {
        for (DWORD i = 0; i < tcpTable->dwNumEntries; i++) {
            MIB_TCPROW_OWNER_PID& row = tcpTable->table[i];
            
            PortInfo info;
            info.protocol = Protocol::TCP;
            info.localPort = ntohs(static_cast<uint16_t>(row.dwLocalPort));
            info.remotePort = ntohs(static_cast<uint16_t>(row.dwRemotePort));
            info.pid = row.dwOwningPid;
            
            // Convert IP addresses
            struct in_addr localAddr;
            localAddr.S_un.S_addr = row.dwLocalAddr;
            char localIp[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &localAddr, localIp, INET_ADDRSTRLEN);
            info.localAddress = localIp;
            
            struct in_addr remoteAddr;
            remoteAddr.S_un.S_addr = row.dwRemoteAddr;
            char remoteIp[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &remoteAddr, remoteIp, INET_ADDRSTRLEN);
            info.remoteAddress = remoteIp;
            
            info.processName = getProcessName(info.pid);
            info.connectionType = determineConnectionType(info.remoteAddress);
            info.state = getTcpState(row.dwState);
            
            ports.push_back(info);
        }
    }
    
    return ports;
}

std::vector<PortInfo> WindowsPortScanner::scanUdpPorts() {
    std::vector<PortInfo> ports;
    DWORD size = 0;
    
    // Get required buffer size
    GetExtendedUdpTable(nullptr, &size, FALSE, AF_INET, UDP_TABLE_OWNER_PID, 0);
    
    std::vector<BYTE> buffer(size);
    PMIB_UDPTABLE_OWNER_PID udpTable = reinterpret_cast<PMIB_UDPTABLE_OWNER_PID>(buffer.data());
    
    if (GetExtendedUdpTable(udpTable, &size, FALSE, AF_INET, UDP_TABLE_OWNER_PID, 0) == NO_ERROR) {
        for (DWORD i = 0; i < udpTable->dwNumEntries; i++) {
            MIB_UDPROW_OWNER_PID& row = udpTable->table[i];
            
            PortInfo info;
            info.protocol = Protocol::UDP;
            info.localPort = ntohs(static_cast<uint16_t>(row.dwLocalPort));
            info.remotePort = 0;
            info.pid = row.dwOwningPid;
            
            // Convert IP address
            struct in_addr localAddr;
            localAddr.S_un.S_addr = row.dwLocalAddr;
            char localIp[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &localAddr, localIp, INET_ADDRSTRLEN);
            info.localAddress = localIp;
            
            info.remoteAddress = "*";
            info.processName = getProcessName(info.pid);
            info.connectionType = ConnectionType::LISTENING;
            info.state = "LISTENING";
            
            ports.push_back(info);
        }
    }
    
    return ports;
}

std::string WindowsPortScanner::getProcessName(uint32_t pid) {
    if (pid == 0) {
        return "System";
    }
    
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return "Unknown";
    }
    
    PROCESSENTRY32W pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32W);
    
    std::string processName = "Unknown";
    
    if (Process32FirstW(snapshot, &pe32)) {
        do {
            if (pe32.th32ProcessID == pid) {
                // Convert wide string to narrow string
                int size = WideCharToMultiByte(CP_UTF8, 0, pe32.szExeFile, -1, nullptr, 0, nullptr, nullptr);
                std::string name(size - 1, 0);
                WideCharToMultiByte(CP_UTF8, 0, pe32.szExeFile, -1, &name[0], size, nullptr, nullptr);
                processName = name;
                break;
            }
        } while (Process32NextW(snapshot, &pe32));
    }
    
    CloseHandle(snapshot);
    return processName;
}

ConnectionType WindowsPortScanner::determineConnectionType(const std::string& remoteAddress) {
    if (remoteAddress == "0.0.0.0" || remoteAddress == "*" || remoteAddress.empty()) {
        return ConnectionType::LISTENING;
    }
    
    // Check for loopback addresses
    if (remoteAddress.find("127.") == 0 || remoteAddress == "::1") {
        return ConnectionType::INTERNAL;
    }
    
    return ConnectionType::EXTERNAL;
}

std::string WindowsPortScanner::getTcpState(uint32_t state) {
    switch (state) {
        case MIB_TCP_STATE_CLOSED:      return "CLOSED";
        case MIB_TCP_STATE_LISTEN:      return "LISTENING";
        case MIB_TCP_STATE_SYN_SENT:    return "SYN_SENT";
        case MIB_TCP_STATE_SYN_RCVD:    return "SYN_RECEIVED";
        case MIB_TCP_STATE_ESTAB:       return "ESTABLISHED";
        case MIB_TCP_STATE_FIN_WAIT1:   return "FIN_WAIT1";
        case MIB_TCP_STATE_FIN_WAIT2:   return "FIN_WAIT2";
        case MIB_TCP_STATE_CLOSE_WAIT:  return "CLOSE_WAIT";
        case MIB_TCP_STATE_CLOSING:     return "CLOSING";
        case MIB_TCP_STATE_LAST_ACK:    return "LAST_ACK";
        case MIB_TCP_STATE_TIME_WAIT:   return "TIME_WAIT";
        case MIB_TCP_STATE_DELETE_TCB:  return "DELETE_TCB";
        default:                        return "UNKNOWN";
    }
}

#endif // _WIN32

