# I2C Monitor

A real-time I2C bus monitor for SAMD21/SAMD51 microcontrollers that captures and displays I2C bus activity via SerialUSB. Decodes addresses (7-bit and 10-bit), ACK/NACK bits, and START/STOP conditions with nanosecond precision edge detection.

## Hardware Requirements

### Recommended: SAMD51 (SparkFun Redboard Turbo)

- **Board**: SparkFun Redboard Turbo (SAMD51)
- **CPU Speed**: 120 MHz (supports up to 1000 kHz I2C monitoring)
- **Upload Method**: JLink
- **Output**: SerialUSB (USB CDC)
- **I2C Monitor Pins**:
  - SDA: D20 (PA22)
  - SCL: D21 (PA23)

### Alternative: SAMD21 (limited to 100 kHz I2C)

- **Board**: SparkFun SAMD21 Dev USB or Arduino Zero
- **Limitation**: Works reliably only at standard 100 kHz I2C speed (default)
- **Note**: Higher speeds (400 kHz Fast Mode) may work but are not guaranteed due to lower CPU clock (48 MHz)

**Why SAMD51?** The higher clock speed enables reliable edge capture at faster I2C speeds (up to 1000 kHz). For general-purpose I2C monitoring at standard speeds, SAMD21 works fine.

## Features

- Real-time I2C bus monitoring with ISR-driven edge capture
- Decodes and displays:
  - `[START]` - Start condition (SDA falls while SCL high)
  - `[RESTART]` - Repeated start condition (START mid-transaction)
  - `[ADDR:0xXX(R/W)]` - 7-bit address with read/write bit
  - `[ADDR:0xXXX(R/W)]` - 10-bit address with read/write bit
  - `[0xXX]` - Data byte transfers (in hexadecimal)
  - `[ACK]` - Acknowledge bit (SDA low during 9th clock)
  - `[NACK]` - Not-acknowledge bit (SDA high during 9th clock)
  - `[STOP]` - Stop condition (SDA rises while SCL high)
- Transaction and byte counting
- Passive monitoring—does not interfere with I2C bus
- Supports I2C speeds from 100 kHz to 400 kHz (SAMD51: up to 1000 kHz)

## Output Format

The monitor outputs color-coded I2C transactions in real-time:

```text
=== PING ===
[START] [ADDR:0x6F(W)] [ACK] [STOP]

=== READ REQUEST ===
[START] [ADDR:0x6F(W)] [ACK] [0x04] [ACK] [RESTART] [ADDR:0x6F(R)] [ACK] [0x3B] [ACK] [0x9F] [NACK] [STOP]

=== 10-BIT ADDRESS WRITE ===
[START] [ADDR:0x2A5(W)] [ACK] [0x55] [ACK] [STOP]
```

**Color Scheme:**

- **[START]** — Green `[START condition]`
- **[RESTART]** — Yellow `[Repeated START mid-transaction]`
- **[ADDR:0xXX(R/W)]** — Cyan `[Address with read/write bit]`
- **[0xXX]** — Cyan `[Data bytes]`
- **[ACK]** — Green `[Acknowledge bit]`
- **[NACK]** — Red `[Not-acknowledge bit]`
- **[STOP]** — Blue `[STOP condition]`

## Setup

### 1. Install Dependencies

```bash
# Install PlatformIO
pip install platformio

# Clone this repository
cd ~/Documents/src
git clone https://github.com/crabel99/I2CMonitor.git
cd I2CMonitor
```

**Required Dependencies:**

This project requires locally cloned dependencies due to PlatformIO's Unity test framework limitations:

1. **Unity Test Framework** (ThrowTheSwitch/Unity)

   - Clone to `~/Documents/src/Unity`
   - Requires custom `library.json` and `platformio-build.py` for PlatformIO integration
   - These files are included in `extras/unity-platformio/` in this repo
   - Copy them to your Unity clone:

     ```bash
     cd ~/Documents/src
     git clone https://github.com/ThrowTheSwitch/Unity.git
     cp I2CMonitor/extras/unity-platformio/* Unity/
     ```

2. **DebugUtils** (Serial debugging macros)
   - Clone from: <https://github.com/crabel99/DebugUtils>
   - Path: `~/Documents/src/DebugUtils/`
   - Provides `_PP()`, `_PL()`, and `SERIAL_PORT` macros for debug output

3. **SerialRTT** (JLink RTT over Serial for embedded tests)
   - Clone from: <https://github.com/crabel99/SerialRTT>
   - Path: `~/Documents/src/SerialRTT/`
   - Required for embedded test output via JLink RTT

```bash
# Clone all dependencies
cd ~/Documents/src

# Unity with PlatformIO integration
git clone https://github.com/ThrowTheSwitch/Unity.git
cp I2CMonitor/extras/unity-platformio/* Unity/

# DebugUtils
git clone https://github.com/crabel99/DebugUtils.git

# SerialRTT (for embedded tests)
git clone https://github.com/crabel99/SerialRTT.git
```

**Why local clones?** PlatformIO's Unity package lacks the extras (fixture, memory, BDD) needed for advanced testing. Using `file://` paths in `platformio.ini` allows custom Unity builds with full test framework support.

### 2. Hardware Connections

**SAMD51/SAMD21 Board:**

- Connect via USB (for SerialUSB output)
- Connect JLink to SWD debug port

**I2C Bus:**

- Connect I2C SDA line to D20 (PA22)
- Connect I2C SCL line to D21 (PA23)
- Connect common ground to your I2C device
- Verify pull-up resistors on I2C bus (typically 4.7 kΩ)

### 3. Build and Upload

```bash
# Build and upload firmware
pio run --target upload

# (Optional) For SAMD21, ensure I2C speed is 100 kHz or lower
# Modify platformio.ini if needed for different boards
```

### 4. Monitor Output

```bash
# Open serial monitor at 115200 baud
pio device monitor

# Or use any serial terminal:
# - macOS: screen /dev/tty.usbmodem* 115200
# - Linux: screen /dev/ttyACM0 115200
# - Windows: Use PuTTY at COM port, 115200 baud
```

## Usage

1. **Upload firmware** to your SAMD21/SAMD51 board
2. **Open serial monitor** at 115200 baud
3. **Connect I2C device** to D20 (SDA) and D21 (SCL)
4. **Perform I2C transactions**—the monitor displays all bus activity in real-time

### Example: Monitoring a Device

```bash
$ pio device monitor
[START] [ADDR:0x6F(W)] [ACK] [STOP]
[START] [ADDR:0x48(W)] [ACK] [0x01] [ACK] [0x42] [ACK] [STOP]
```

## Firmware Variants

The codebase supports multiple configurations:

- **Native Tests** (`pio test -e native`): Synthetic I2C edge generation for unit testing
- **Embedded Tests** (`pio test -e embedded`): Real hardware testing via JLink RTT
- **Production** (`pio run -t upload`): Full monitoring firmware for SAMD21/SAMD51

## Docs

The `docs/` folder contains CSV extracts from Microchip SAMD21/SAMD51 datasheets used as quick references when selecting pins and peripherals:

- **SAMD51_Table_1-1.csv / SAMD51_Table_1-2.csv / SAMD51_Table_6-1.csv** — Device feature tables and SERCOM/pinout references for SAME5x (used to confirm port groups for SDA/SCL).
- **SAMD21_Table_2-1.csv / SAMD21_Table_7-2.csv** — Device feature tables and pin multiplexing references for SAMD21.

These are data-only references (no code) to keep pin/port compatibility visible in-repo.

## Technical Notes

- **Passive Monitoring**: The monitor only reads I2C lines; it does not drive them
- **Edge Capture**: Uses ISR (interrupt service routine) for sub-microsecond edge detection
- **Port Requirement**: SDA and SCL must be on the same PORT group (PA or PB)
- **Buffer Size**: 4096-entry circular edge buffer
- **Transaction Counting**: Tracks each START→STOP sequence as one transaction
- **Address Parsing**:
  - 7-bit: bits 7–1 of first byte
  - 10-bit: format 11110XX + R/W in first byte, full 8-bit value in second byte

## Troubleshooting

### No output on SerialUSB

- Verify USB cable is connected and recognized
- Check correct serial port in monitor settings
- Wait 2–3 seconds after board reset for SerialUSB initialization
- Try pressing the board's reset button

### Garbled or missing I2C data

- Verify SDA (D20) and SCL (D21) connections are correct
- Check I2C pull-up resistors are present (typically 4.7 kΩ to 10 kΩ)
- For SAMD21: ensure I2C speed is ≤ 100 kHz
- For SAMD51: I2C speed can be up to 400 kHz (or 1000 kHz experimental)
- Reduce I2C speed if experiencing data corruption
- Check for electrical noise on I2C lines

### Upload fails

- Verify JLink is connected to SWD debug port
- Ensure JLink drivers are installed (`brew install segger-jlink` on macOS)
- Confirm JLink is recognized: `jlink -? | head` should show version info
- Try power-cycling the board and JLink adapter

### ACK/NACK detection issues

- Ensure I2C pull-ups are present and properly valued
- Verify SCL and SDA pins on same PORT group
- Check for excessive I2C bus capacitance (long wires)

## Testing

```bash
# Run native unit tests (synthetic I2C)
pio test -e native -v

# Run embedded tests on hardware (requires JLink + board)
pio test -e embedded -v

# Expected output: 4 native tests + 3 embedded tests PASS
```

**Hardware jumpers for embedded tests:**

- Embedded tests run on a single board: jumper the Wire pins to the monitor pins.
- `MonitorPing` uses a Qwiic Button at default address 0x6F; ensure the Qwiic button is on the bus.
- Jumpers must be installed for `MonitorPing`:
  - Wire (device under test): SDA = D20, SCL = D21
  - Monitor (edge capture): SDA = D11, SCL = D12
  - Jumper D20→D11 and D21→D12, and share common ground (JLink + board).

- `SimulatePing` uses the the same jumpers at as `MonitorPing` but the pin functions are swapped.

Without these jumpers (or without the Qwiic Button connected for `MonitorPing`), embedded tests will capture zero edges and fail ACK/transaction counts.
Note: For both of these tests to provide the correct output `SimulatePing` requires that no I2C device is connected with the address `0x70`.

## Performance

| Metric | SAMD51 | SAMD21 |
| ------ | ------ | ------ |
| CPU Clock | 120 MHz | 48 MHz |
| I2C Speed (reliable) | up to 1000 kHz | 100 kHz |
| Edge Buffer Size | 4096 entries | 4096 entries |
| ISR Latency | < 2 µs | < 5 µs |

## License

MIT License - feel free to modify and use for your projects.
