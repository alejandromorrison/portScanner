#pragma once

#ifndef _WIN32

#include "PortScanner.h"
#include <memory>

class LinuxPortScanner : public PortScanner {
public:
    LinuxPortScanner();
    ~LinuxPortScanner() override;
    
    std::vector<PortInfo> scanPorts(const ScanOptions& options) override;

private:
    std::vector<PortInfo> scanTcpPorts();
    std::vector<PortInfo> scanUdpPorts();
    std::string getProcessName(uint32_t pid);
    ConnectionType determineConnectionType(const std::string& remoteAddress);
    std::string parseProcNetFile(const std::string& filename, Protocol protocol);
};

#endif // !_WIN32

