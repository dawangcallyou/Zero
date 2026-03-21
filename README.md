# Zero

Build Windows client with configurable IP and port.

## Requirements

**Linux (Kali):**
```bash
sudo apt install mingw-w64 cmake make python3
```

**Windows:**
- CMake
- Visual Studio or MinGW
- Python 3 (optional, for build script)

## Build

```bash
python3 build_client.py
# or: python3 compile.py
```

Enter IP and ports when prompted. Output: `build/client.exe` (Windows executable).

## Manual (CMake)

```bash
cmake -B build -DCLIENT_ADDR1=192 -DCLIENT_ADDR2=168 -DCLIENT_ADDR3=10 -DCLIENT_ADDR4=230 -DCLIENT_PORT=44565 -DCLIENT_PORT_TWO=45845
# On Linux add: -DCMAKE_TOOLCHAIN_FILE=mingw-toolchain.cmake
cmake --build build
```

## Files

| File | Description |
|------|-------------|
| client.c | Windows client source |
| peb.h | PEB structures header |
| build_client.py | Build script (IP/port input) |
| compile.py | Alias for build_client.py |
| CMakeLists.txt | CMake config |
| mingw-toolchain.cmake | Cross-compile Linux→Windows |
