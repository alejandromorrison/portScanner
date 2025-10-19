cmake_minimum_required(VERSION 3.15)
project(PortWatchCLI VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include nlohmann/json (header-only library)
include(FetchContent)
FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(json)

# Source files
set(SOURCES
    src/main.cpp
    src/PortScanner.cpp
    src/JsonFormatter.cpp
)

if(WIN32)
    list(APPEND SOURCES src/WindowsPortScanner.cpp)
else()
    list(APPEND SOURCES src/LinuxPortScanner.cpp)
endif()

# Create executable
add_executable(portwatchcli ${SOURCES})

# Link libraries
target_link_libraries(portwatchcli PRIVATE nlohmann_json::nlohmann_json)

if(WIN32)
    target_link_libraries(portwatchcli PRIVATE iphlpapi ws2_32)
endif()

# Include directories
target_include_directories(portwatchcli PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Installation
install(TARGETS portwatchcli DESTINATION bin)

