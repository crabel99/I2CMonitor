# Unity PlatformIO Integration Files

This directory contains the necessary files to make Unity Test Framework compatible with PlatformIO's build system.

## Files

- **library.json** - PlatformIO library manifest for Unity
- **platformio-build.py** - Build script that includes Unity extras (fixture, memory, BDD)

## Usage

Copy these files to your local Unity clone:

```bash
cd ~/Documents/src
git clone https://github.com/ThrowTheSwitch/Unity.git
cp I2CMonitor/extras/unity-platformio/* Unity/
```

## Why These Files Are Needed

The official Unity repository doesn't include PlatformIO integration out-of-the-box. The `library.json` tells PlatformIO how to build Unity, and `platformio-build.py` ensures the extras modules (fixture, memory, BDD) are included in test builds.

Without these files, PlatformIO's Unity package only includes the basic Unity core, lacking the advanced test fixtures used in this project.

## References

- Unity Test Framework: <https://github.com/ThrowTheSwitch/Unity>
- PlatformIO Library Spec: <https://docs.platformio.org/en/latest/librarymanager/config.html>
