#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <memory>

enum class Protocol {
    TCP,
    UDP,
    ALL
};

enum class ConnectionType {
    INTERNAL,
    EXTERNAL,
    LISTENING
};

struct PortInfo {
    Protocol protocol;
    uint16_t localPort;
    std::string localAddress;
    uint16_t remotePort;
    std::string remoteAddress;
    uint32_t pid;
    std::string processName;
    ConnectionType connectionType;
    std::string state;
};

struct ScanOptions {
    Protocol protocol = Protocol::ALL;
    uint16_t portRangeStart = 0;
    uint16_t portRangeEnd = 65535;
    uint32_t filterPid = 0;
    bool jsonOutput = false;
};

class PortScanner {
public:
    virtual ~PortScanner() = default;
    virtual std::vector<PortInfo> scanPorts(const ScanOptions& options) = 0;
    
    static std::unique_ptr<PortScanner> create();
};

