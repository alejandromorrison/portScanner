#ifndef _WIN32

#include "LinuxPortScanner.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdexcept>
#include <dirent.h>

LinuxPortScanner::LinuxPortScanner() {
    // Check if we have read access to /proc/net
    if (access("/proc/net/tcp", R_OK) != 0) {
        throw std::runtime_error("Cannot access /proc/net/tcp. May require elevated privileges.");
    }
}

LinuxPortScanner::~LinuxPortScanner() {
    // Nothing to clean up
}

std::vector<PortInfo> LinuxPortScanner::scanPorts(const ScanOptions& options) {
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

std::vector<PortInfo> LinuxPortScanner::scanTcpPorts() {
    std::vector<PortInfo> ports;
    std::ifstream file("/proc/net/tcp");
    
    if (!file.is_open()) {
        return ports;
    }
    
    std::string line;
    std::getline(file, line); // Skip header
    
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string dummy, localAddr, remoteAddr, state;
        uint32_t uid, inode;
        
        iss >> dummy >> localAddr >> remoteAddr >> state >> dummy >> dummy >> dummy >> uid >> dummy >> inode;
        
        PortInfo info;
        info.protocol = Protocol::TCP;
        
        // Parse local address and port
        size_t colonPos = localAddr.find(':');
        if (colonPos != std::string::npos) {
            std::string addrHex = localAddr.substr(0, colonPos);
            std::string portHex = localAddr.substr(colonPos + 1);
            
            uint32_t addr = std::stoul(addrHex, nullptr, 16);
            info.localPort = static_cast<uint16_t>(std::stoul(portHex, nullptr, 16));
            
            struct in_addr inAddr;
            inAddr.s_addr = addr;
            char ipStr[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &inAddr, ipStr, INET_ADDRSTRLEN);
            info.localAddress = ipStr;
        }
        
        // Parse remote address and port
        colonPos = remoteAddr.find(':');
        if (colonPos != std::string::npos) {
            std::string addrHex = remoteAddr.substr(0, colonPos);
            std::string portHex = remoteAddr.substr(colonPos + 1);
            
            uint32_t addr = std::stoul(addrHex, nullptr, 16);
            info.remotePort = static_cast<uint16_t>(std::stoul(portHex, nullptr, 16));
            
            struct in_addr inAddr;
            inAddr.s_addr = addr;
            char ipStr[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &inAddr, ipStr, INET_ADDRSTRLEN);
            info.remoteAddress = ipStr;
        }
        
        // Find PID for this inode
        info.pid = 0; // Will be populated by searching /proc
        info.processName = "Unknown";
        info.connectionType = determineConnectionType(info.remoteAddress);
        
        // Parse state
        int stateNum = std::stoi(state, nullptr, 16);
        switch (stateNum) {
            case 0x01: info.state = "ESTABLISHED"; break;
            case 0x02: info.state = "SYN_SENT"; break;
            case 0x03: info.state = "SYN_RECV"; break;
            case 0x04: info.state = "FIN_WAIT1"; break;
            case 0x05: info.state = "FIN_WAIT2"; break;
            case 0x06: info.state = "TIME_WAIT"; break;
            case 0x07: info.state = "CLOSE"; break;
            case 0x08: info.state = "CLOSE_WAIT"; break;
            case 0x09: info.state = "LAST_ACK"; break;
            case 0x0A: info.state = "LISTENING"; break;
            case 0x0B: info.state = "CLOSING"; break;
            default: info.state = "UNKNOWN"; break;
        }
        
        ports.push_back(info);
    }
    
    return ports;
}

std::vector<PortInfo> LinuxPortScanner::scanUdpPorts() {
    std::vector<PortInfo> ports;
    std::ifstream file("/proc/net/udp");
    
    if (!file.is_open()) {
        return ports;
    }
    
    std::string line;
    std::getline(file, line); // Skip header
    
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string dummy, localAddr, remoteAddr;
        uint32_t uid, inode;
        
        iss >> dummy >> localAddr >> remoteAddr >> dummy >> dummy >> dummy >> dummy >> uid >> dummy >> inode;
        
        PortInfo info;
        info.protocol = Protocol::UDP;
        
        // Parse local address and port
        size_t colonPos = localAddr.find(':');
        if (colonPos != std::string::npos) {
            std::string addrHex = localAddr.substr(0, colonPos);
            std::string portHex = localAddr.substr(colonPos + 1);
            
            uint32_t addr = std::stoul(addrHex, nullptr, 16);
            info.localPort = static_cast<uint16_t>(std::stoul(portHex, nullptr, 16));
            
            struct in_addr inAddr;
            inAddr.s_addr = addr;
            char ipStr[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &inAddr, ipStr, INET_ADDRSTRLEN);
            info.localAddress = ipStr;
        }
        
        info.remoteAddress = "*";
        info.remotePort = 0;
        info.pid = 0;
        info.processName = "Unknown";
        info.connectionType = ConnectionType::LISTENING;
        info.state = "LISTENING";
        
        ports.push_back(info);
    }
    
    return ports;
}

std::string LinuxPortScanner::getProcessName(uint32_t pid) {
    if (pid == 0) {
        return "Unknown";
    }
    
    std::string commPath = "/proc/" + std::to_string(pid) + "/comm";
    std::ifstream commFile(commPath);
    
    if (commFile.is_open()) {
        std::string name;
        std::getline(commFile, name);
        return name;
    }
    
    return "Unknown";
}

ConnectionType LinuxPortScanner::determineConnectionType(const std::string& remoteAddress) {
    if (remoteAddress == "0.0.0.0" || remoteAddress == "*" || remoteAddress.empty()) {
        return ConnectionType::LISTENING;
    }
    
    // Check for loopback addresses
    if (remoteAddress.find("127.") == 0 || remoteAddress == "::1") {
        return ConnectionType::INTERNAL;
    }
    
    return ConnectionType::EXTERNAL;
}

std::string LinuxPortScanner::parseProcNetFile(const std::string& filename, Protocol protocol) {
    // Helper function for future expansion
    return "";
}

#endif // !_WIN32

