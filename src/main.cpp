#include "PortScanner.h"
#include "JsonFormatter.h"
#include <iostream>
#include <string>
#include <cstring>

void printUsage(const char* programName) {
    std::cout << "PortWatchCLI - Local Port Usage Inspector\n\n";
    std::cout << "Usage: " << programName << " [OPTIONS]\n\n";
    std::cout << "Options:\n";
    std::cout << "  --protocol <tcp|udp|all>    Filter by protocol (default: all)\n";
    std::cout << "  --port-range <start-end>    Filter by port range (e.g., 8000-9000)\n";
    std::cout << "  --pid <process_id>          Filter by process ID\n";
    std::cout << "  --json                      Output in JSON format (default)\n";
    std::cout << "  --help                      Show this help message\n\n";
    std::cout << "Examples:\n";
    std::cout << "  " << programName << " --protocol tcp --json\n";
    std::cout << "  " << programName << " --port-range 8000-9000\n";
    std::cout << "  " << programName << " --pid 1234\n";
}

bool parsePortRange(const std::string& range, uint16_t& start, uint16_t& end) {
    size_t dashPos = range.find('-');
    if (dashPos == std::string::npos) {
        return false;
    }
    
    try {
        start = static_cast<uint16_t>(std::stoi(range.substr(0, dashPos)));
        end = static_cast<uint16_t>(std::stoi(range.substr(dashPos + 1)));
        return start <= end;
    } catch (...) {
        return false;
    }
}

int main(int argc, char* argv[]) {
    ScanOptions options;
    options.jsonOutput = true; // Default to JSON output
    
    // Parse command-line arguments
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        
        if (arg == "--help" || arg == "-h") {
            printUsage(argv[0]);
            return 0;
        }
        else if (arg == "--json") {
            options.jsonOutput = true;
        }
        else if (arg == "--protocol" && i + 1 < argc) {
            std::string protocol = argv[++i];
            if (protocol == "tcp") {
                options.protocol = Protocol::TCP;
            } else if (protocol == "udp") {
                options.protocol = Protocol::UDP;
            } else if (protocol == "all") {
                options.protocol = Protocol::ALL;
            } else {
                std::cerr << "Error: Invalid protocol. Use tcp, udp, or all.\n";
                return 1;
            }
        }
        else if (arg == "--port-range" && i + 1 < argc) {
            std::string range = argv[++i];
            if (!parsePortRange(range, options.portRangeStart, options.portRangeEnd)) {
                std::cerr << "Error: Invalid port range format. Use start-end (e.g., 8000-9000).\n";
                return 1;
            }
        }
        else if (arg == "--pid" && i + 1 < argc) {
            try {
                options.filterPid = static_cast<uint32_t>(std::stoul(argv[++i]));
            } catch (...) {
                std::cerr << "Error: Invalid PID.\n";
                return 1;
            }
        }
        else {
            std::cerr << "Error: Unknown option '" << arg << "'\n";
            printUsage(argv[0]);
            return 1;
        }
    }
    
    try {
        // Create platform-specific scanner
        auto scanner = PortScanner::create();
        
        // Scan ports
        auto results = scanner->scanPorts(options);
        
        // Output results
        if (options.jsonOutput) {
            std::cout << JsonFormatter::formatResults(results, options) << std::endl;
        } else {
            // Plain text output (optional)
            std::cout << "Found " << results.size() << " active ports:\n";
            for (const auto& port : results) {
                std::cout << (port.protocol == Protocol::TCP ? "TCP" : "UDP") << " "
                          << port.localAddress << ":" << port.localPort;
                if (port.remotePort > 0) {
                    std::cout << " -> " << port.remoteAddress << ":" << port.remotePort;
                }
                std::cout << " (PID: " << port.pid << ", " << port.processName << ")\n";
            }
        }
        
        return 0;
    }
    catch (const std::exception& e) {
        if (options.jsonOutput) {
            std::cerr << JsonFormatter::formatError(e.what()) << std::endl;
        } else {
            std::cerr << "Error: " << e.what() << std::endl;
        }
        return 1;
    }
}

