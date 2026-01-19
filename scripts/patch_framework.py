Import("env")
import os


def patch_hardwareserial(source, target, env):
    """Patch HardwareSerial.h to add inline implementations to avoid vtable issues"""
    framework_dir = env.PioPlatform().get_package_dir("framework-arduino-samd-sparkfun")
    hardwareserial_path = os.path.join(
        framework_dir, "cores", "arduino", "HardwareSerial.h"
    )

    if not os.path.exists(hardwareserial_path):
        print(f"Warning: HardwareSerial.h not found at {hardwareserial_path}")
        return

    with open(hardwareserial_path, "r") as f:
        content = f.read()

    # Check if already patched
    if "virtual void begin(unsigned long) {}" in content:
        print("HardwareSerial.h already patched")
        return

    # Apply patch: add inline implementations to begin() and end()
    original = """  public:
    virtual void begin(unsigned long);
    virtual void begin(unsigned long baudrate, uint16_t config);
    virtual void end();"""

    patched = """  public:
    virtual void begin(unsigned long) {}
    virtual void begin(unsigned long, uint16_t) {}
    virtual void end() {}"""

    if original in content:
        content = content.replace(original, patched)
        with open(hardwareserial_path, "w") as f:
            f.write(content)
        print(f"✓ Patched {hardwareserial_path} to fix vtable issue")
    else:
        print(f"Warning: Could not find expected pattern in HardwareSerial.h")


# Run patch before compiling
patch_hardwareserial(None, None, env)
