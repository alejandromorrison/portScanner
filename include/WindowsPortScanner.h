#pragma once

#ifdef _WIN32

#include "PortScanner.h"
#include <memory>

class WindowsPortScanner : public PortScanner {
public:
    WindowsPortScanner();
    ~WindowsPortScanner() override;
    
    std::vector<PortInfo> scanPorts(const ScanOptions& options) override;

private:
    std::vector<PortInfo> scanTcpPorts();
    std::vector<PortInfo> scanUdpPorts();
    std::string getProcessName(uint32_t pid);
    ConnectionType determineConnectionType(const std::string& remoteAddress);
    std::string getTcpState(uint32_t state);
};

#endif // _WIN32

