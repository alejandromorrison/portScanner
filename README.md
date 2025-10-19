# PortWatchCLI – Local Port Usage Inspector

![Version](https://img.shields.io/badge/version-1.0.0-blue)
![License](https://img.shields.io/badge/license-MIT-green)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey)

A lightweight C++ command-line tool that scans the local machine for open and active ports, classifies them as internal or external, and outputs structured JSON for inspection or logging.

## 🎯 Purpose

PortWatchCLI is designed to be used **exclusively via CLI** by developers, sysadmins, or engineers who need to:
- Debug port conflicts
- Monitor local services
- Audit open ports for security or performance
- Identify which processes are using specific ports

## ✨ Features

- ✅ Scans active TCP and UDP ports
- ✅ Maps ports to process IDs (PIDs) and process names
- ✅ Classifies connections as internal (loopback) or external (remote IP)
- ✅ Outputs results in JSON format
- ✅ Supports filtering by protocol, port range, or PID
- ✅ Cross-platform (Windows and Linux)
- ✅ Shows connection states (ESTABLISHED, LISTENING, etc.)
- ✅ **Global installation** support (run without `./`)

## 🛠️ Tech Stack

- **C++17** (core logic and system-level access)
- **JSON output** via [nlohmann/json](https://github.com/nlohmann/json)
- **Platform-specific modules**:
  - Windows: `GetExtendedTcpTable` / `GetExtendedUdpTable` APIs
  - Linux: `/proc/net/tcp` and `/proc/net/udp` parsing

## 📋 Prerequisites

### Windows
- CMake 3.15 or higher
- Visual Studio 2019 or higher (with C++ tools)
- Internet connection (for downloading nlohmann/json during build)

### Linux
- CMake 3.15 or higher
- GCC 7+ or Clang 6+
- Internet connection (for downloading nlohmann/json during build)

## 🚀 Building from Source

### Windows (Visual Studio)

```bash
# Clone or navigate to the project directory
cd PortWatchCLI

# Create build directory
mkdir build
cd build

# Generate Visual Studio solution
cmake ..

# Build the project
cmake --build . --config Release

# The executable will be in: build\Release\portwatchcli.exe
```

### Windows (MinGW)

```bash
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
cmake --build .
```

### Linux

```bash
mkdir build
cd build
cmake ..
make

# The executable will be: build/portwatchcli
```

### Global Installation (Run without `./`)

#### Windows (Run as Administrator)
```cmd
install_global.bat
```

#### Linux (Run with sudo)
```bash
sudo ./install_global.sh
```

After installation, you can run `portwatchcli` from anywhere without `./`!

### Installation (Optional)

```bash
# From the build directory
cmake --install .
```

This installs `portwatchcli` to your system's bin directory.

## 📖 Usage

### Basic Usage

```bash
# Scan all ports (TCP and UDP)
portwatchcli --json

# Scan TCP ports only
portwatchcli --protocol tcp --json

# Scan UDP ports only
portwatchcli --protocol udp --json
```

### Filtering

```bash
# Filter by port range
portwatchcli --port-range 8000-9000 --json

# Filter by specific process ID
portwatchcli --pid 1234 --json

# Combine filters
portwatchcli --protocol tcp --port-range 3000-5000 --json
```

### Help

```bash
portwatchcli --help
```

## 📊 Example Output

```json
{
  "metadata": {
    "total_connections": 42,
    "scan_options": {
      "protocol": "all",
      "port_range_start": 0,
      "port_range_end": 65535,
      "filter_pid": 0
    }
  },
  "connections": [
    {
      "protocol": "tcp",
      "local_address": "127.0.0.1",
      "local_port": 3000,
      "remote_address": "127.0.0.1",
      "remote_port": 52341,
      "pid": 12345,
      "process_name": "node.exe",
      "connection_type": "internal",
      "state": "ESTABLISHED"
    },
    {
      "protocol": "tcp",
      "local_address": "0.0.0.0",
      "local_port": 8080,
      "remote_address": "0.0.0.0",
      "remote_port": 0,
      "pid": 5678,
      "process_name": "python.exe",
      "connection_type": "listening",
      "state": "LISTENING"
    },
    {
      "protocol": "udp",
      "local_address": "0.0.0.0",
      "local_port": 53,
      "remote_address": "*",
      "remote_port": 0,
      "pid": 1024,
      "process_name": "dns.exe",
      "connection_type": "listening",
      "state": "LISTENING"
    }
  ]
}
```

## 🔧 Command-Line Options

| Option | Description | Example |
|--------|-------------|---------|
| `--protocol <tcp\|udp\|all>` | Filter by protocol | `--protocol tcp` |
| `--port-range <start-end>` | Filter by port range | `--port-range 8000-9000` |
| `--pid <process_id>` | Filter by process ID | `--pid 1234` |
| `--json` | Output in JSON format (default) | `--json` |
| `--help` | Show help message | `--help` |

## 🏗️ Project Structure

```
PortWatchCLI/
├── CMakeLists.txt          # Build configuration
├── README.md               # This file
├── include/
│   ├── PortScanner.h       # Abstract scanner interface
│   ├── JsonFormatter.h     # JSON output formatter
│   ├── WindowsPortScanner.h # Windows implementation
│   └── LinuxPortScanner.h   # Linux implementation
└── src/
    ├── main.cpp            # CLI entry point
    ├── PortScanner.cpp     # Factory implementation
    ├── JsonFormatter.cpp   # JSON formatting logic
    ├── WindowsPortScanner.cpp # Windows-specific scanning
    └── LinuxPortScanner.cpp   # Linux-specific scanning
```

## 🔐 Permissions

### Windows
- No special permissions required for basic usage
- Administrator privileges may be needed to see all process names

### Linux
- Reading `/proc/net/tcp` and `/proc/net/udp` typically requires no special permissions
- Use `sudo` if you encounter permission errors:
  ```bash
  sudo ./portwatchcli --json
  ```

## 🐛 Troubleshooting

### Windows: "Failed to initialize Winsock"
- Ensure Windows Sockets API is available
- Try running as Administrator

### Linux: "Cannot access /proc/net/tcp"
- Run with `sudo` for full access
- Verify `/proc` filesystem is mounted

### Build Error: "Could not find nlohmann/json"
- Ensure you have internet connectivity during the build
- CMake will automatically download the library via FetchContent

## 🤝 Contributing

Contributions are welcome! Feel free to:
- Report bugs
- Suggest features
- Submit pull requests

## 📄 License

MIT License - feel free to use this tool in your projects.

## 🔮 Future Enhancements

- [ ] IPv6 support
- [ ] Export to CSV format
- [ ] Real-time monitoring mode
- [ ] Port scan history tracking
- [ ] macOS support
- [ ] GUI frontend

## 📞 Support

For issues, questions, or suggestions, please open an issue on the project repository.

---

**Made with ❤️ for developers who love clean, efficient port monitoring**

