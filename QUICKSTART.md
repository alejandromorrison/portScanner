# 🚀 Quick Start Guide

Get PortWatchCLI up and running in under 5 minutes!

## Windows

### Option 1: Using the Build Script (Easiest)

1. Open PowerShell or Command Prompt in the project directory
2. Run the build script:
   ```cmd
   build.bat
   ```
3. Once complete, test the tool:
   ```cmd
   cd build\Release
   portwatchcli.exe --help
   ```

### Option 2: Manual Build

```cmd
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Linux

### Option 1: Using the Build Script (Easiest)

1. Make the script executable:
   ```bash
   chmod +x build.sh
   ```
2. Run the build script:
   ```bash
   ./build.sh
   ```
3. Test the tool:
   ```bash
   ./build/portwatchcli --help
   ```

### Option 2: Manual Build

```bash
mkdir build
cd build
cmake ..
make
```

## 📝 First Commands to Try

### 1. View all active ports
```bash
portwatchcli --json
```

### 2. Check TCP ports only
```bash
portwatchcli --protocol tcp
```

### 3. Find what's using a specific port range
```bash
portwatchcli --port-range 3000-9000
```

### 4. Monitor a specific process
```bash
portwatchcli --pid 1234
```

## 💡 Tips

- **Save output to a file:**
  ```bash
  portwatchcli --json > ports.json
  ```

- **Filter with external tools:**
  ```bash
  portwatchcli --json | jq '.connections[] | select(.state == "LISTENING")'
  ```

- **On Linux, use sudo for full process details:**
  ```bash
  sudo ./portwatchcli --json
  ```

## 🔍 Understanding the Output

The JSON output contains two main sections:

1. **metadata** - Information about the scan (total connections, filters used)
2. **connections** - Array of active port connections with details:
   - `protocol`: tcp or udp
   - `local_port`: The port number on your machine
   - `pid`: Process ID using the port
   - `process_name`: Name of the process
   - `connection_type`: internal, external, or listening
   - `state`: Connection state (ESTABLISHED, LISTENING, etc.)

## ❓ Troubleshooting

**Problem:** CMake not found
- **Solution:** Install CMake from https://cmake.org/download/

**Problem:** Compiler not found (Windows)
- **Solution:** Install Visual Studio with C++ tools or MinGW

**Problem:** Permission denied (Linux)
- **Solution:** Run with `sudo ./portwatchcli --json`

For more details, see [README.md](README.md)

