#include "PortScanner.h"

#ifdef _WIN32
#include "WindowsPortScanner.h"
#else
#include "LinuxPortScanner.h"
#endif

std::unique_ptr<PortScanner> PortScanner::create() {
#ifdef _WIN32
    return std::make_unique<WindowsPortScanner>();
#else
    return std::make_unique<LinuxPortScanner>();
#endif
}

