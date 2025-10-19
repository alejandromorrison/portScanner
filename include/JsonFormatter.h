#pragma once

#include "PortScanner.h"
#include <string>
#include <vector>

class JsonFormatter {
public:
    static std::string formatResults(const std::vector<PortInfo>& ports, const ScanOptions& options);
    static std::string formatError(const std::string& error);
};

