#include "JsonFormatter.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

std::string JsonFormatter::formatResults(const std::vector<PortInfo>& ports, const ScanOptions& options) {
    json result;
    
    // Add metadata
    result["metadata"] = {
        {"total_connections", ports.size()},
        {"scan_options", {
            {"protocol", options.protocol == Protocol::TCP ? "tcp" : 
                        (options.protocol == Protocol::UDP ? "udp" : "all")},
            {"port_range_start", options.portRangeStart},
            {"port_range_end", options.portRangeEnd},
            {"filter_pid", options.filterPid}
        }}
    };
    
    // Add connections
    json connections = json::array();
    
    for (const auto& port : ports) {
        json conn;
        conn["protocol"] = port.protocol == Protocol::TCP ? "tcp" : "udp";
        conn["local_address"] = port.localAddress;
        conn["local_port"] = port.localPort;
        conn["remote_address"] = port.remoteAddress;
        conn["remote_port"] = port.remotePort;
        conn["pid"] = port.pid;
        conn["process_name"] = port.processName;
        conn["connection_type"] = port.connectionType == ConnectionType::INTERNAL ? "internal" :
                                   (port.connectionType == ConnectionType::EXTERNAL ? "external" : "listening");
        conn["state"] = port.state;
        
        connections.push_back(conn);
    }
    
    result["connections"] = connections;
    
    return result.dump(2); // Pretty print with 2-space indentation
}

std::string JsonFormatter::formatError(const std::string& error) {
    json result;
    result["error"] = error;
    result["success"] = false;
    return result.dump(2);
}

