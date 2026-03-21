#!/usr/bin/env python3
"""
build_client.py - Get IP and port from user, build client.c via CMake
Run: python3 build_client.py
"""

import os
import re
import subprocess
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
BUILD_DIR = "build"


def parse_ip(ip: str):
    m = re.match(r"^(\d{1,3})\.(\d{1,3})\.(\d{1,3})\.(\d{1,3})$", ip.strip())
    if not m:
        return None
    parts = [int(x) for x in m.groups()]
    if any(p > 255 for p in parts):
        return None
    return tuple(parts)


def main():
    os.chdir(SCRIPT_DIR)

    print("IP (e.g. 192.168.10.230): ", end="")
    ip = input().strip()
    parts = parse_ip(ip)
    if not parts:
        print("Error: invalid IP, use x.x.x.x")
        sys.exit(1)

    print("Port (e.g. 44565): ", end="")
    try:
        port1 = int(input().strip())
        if not 1 <= port1 <= 65535:
            raise ValueError()
    except (ValueError, EOFError):
        print("Error: invalid port (1-65535)")
        sys.exit(1)

    print("Port two (Enter = same): ", end="")
    port2_str = input().strip()
    if not port2_str:
        port2 = port1
    else:
        try:
            port2 = int(port2_str)
            if not 1 <= port2 <= 65535:
                port2 = port1
        except ValueError:
            port2 = port1

    a1, a2, a3, a4 = parts
    print(f"\nConfig: IP={ip}, port1={port1}, port2={port2}")

    # cmake configure
    cmake_cmd = [
        "cmake", "-B", BUILD_DIR,
        f"-DCLIENT_ADDR1={a1}", f"-DCLIENT_ADDR2={a2}",
        f"-DCLIENT_ADDR3={a3}", f"-DCLIENT_ADDR4={a4}",
        f"-DCLIENT_PORT={port1}", f"-DCLIENT_PORT_TWO={port2}",
    ]
    if sys.platform == "linux":
        toolchain = os.path.join(SCRIPT_DIR, "mingw-toolchain.cmake")
        if not os.path.isfile(toolchain):
            print(f"Error: mingw-toolchain.cmake not found at {toolchain}")
            print("Install: sudo apt install mingw-w64 cmake make")
            sys.exit(1)
        cmake_cmd.append(f"-DCMAKE_TOOLCHAIN_FILE={toolchain}")

    print("Run:", " ".join(cmake_cmd))
    if subprocess.run(cmake_cmd).returncode != 0:
        print("CMake configure failed")
        sys.exit(1)

    # cmake build
    build_cmd = ["cmake", "--build", BUILD_DIR]
    print("Run:", " ".join(build_cmd))
    if subprocess.run(build_cmd).returncode != 0:
        print("Build failed")
        sys.exit(1)

    print(f"\nDone: {BUILD_DIR}/client.exe (Windows)")


if __name__ == "__main__":
    main()
