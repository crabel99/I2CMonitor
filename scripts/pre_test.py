#!/usr/bin/env python3
"""
Pre-test script: Start J-Link RTT socket before tests run
"""

import subprocess
import time
import os
import socket

try:
    # SCons will provide `env` here when run by PlatformIO
    Import("env")  # type: ignore
except Exception:
    # Script must be run by PlatformIO, Import will be available
    raise RuntimeError(
        "This script must be run by PlatformIO as extra_scripts = pre:..."
    )

# Kill any existing J-Link processes
print("🧹 Cleaning up existing J-Link processes...", flush=True)
os.system("pkill -9 JLinkGDBServerCLExe 2>/dev/null || true")
time.sleep(1)

# Start J-Link GDB Server (creates RTT socket on localhost:19021)
print("🔌 Starting J-Link RTT socket on localhost:19021...", flush=True)
jlink_cmd = [
    "JLinkGDBServerCLExe",
    "-select",
    "USB",
    "-device",
    "ATSAMD21E18A",
    "-if",
    "SWD",
    "-speed",
    "4000",
    "-RTTTelnetPort",
    "19021",
]

process = subprocess.Popen(
    jlink_cmd,
    stdin=subprocess.DEVNULL,
    stdout=subprocess.DEVNULL,
    stderr=subprocess.DEVNULL,
    start_new_session=True,  # Detach from parent process group
)

# Wait for socket to be ready
print("⏳ Waiting for RTT socket to be ready...", flush=True)
for attempt in range(20):  # 10 seconds total
    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.settimeout(1)
        result = sock.connect_ex(("localhost", 19021))
        sock.close()
        if result == 0:
            print("✅ RTT socket ready\n", flush=True)
            print(f"J-Link PID: {process.pid}", flush=True)
            break
    except Exception:
        pass
    time.sleep(0.5)
else:
    print("⚠️ WARNING: RTT socket not responding after 10 seconds", flush=True)
    print(f"J-Link PID: {process.pid}", flush=True)
