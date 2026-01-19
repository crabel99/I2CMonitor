#pragma once

#include <Arduino.h>
#include <Wire.h>

#define SERIAL_PORT SERIAL_PORT_USBVIRTUAL

#if defined(DEBUG) || defined(UNIT_TEST) || defined(NATIVE_TEST)
#include <debug.h>
#endif

// ANSI Color Codes
#define COLOR_RESET "\033[0m"
#define COLOR_BOLD "\033[1m"
#define COLOR_RED "\033[31m"     // Errors
#define COLOR_GREEN "\033[32m"   // Success/ACK
#define COLOR_YELLOW "\033[33m"  // Warnings
#define COLOR_BLUE "\033[34m"    // Info
#define COLOR_CYAN "\033[36m"    // Data
#define COLOR_MAGENTA "\033[35m" // Events

// Edge event buffer - must be power of 2 for fast ISR modulo via bitwise AND
#define EDGE_BUFFER_SIZE 4096

struct EdgeEvent
{
    uint32_t data; // Raw PORT->Group[0].IN.reg snapshot
#ifdef CAPTURE_TIMESTAMPS
    uint32_t timestamp; // micros() - only captured when timing analysis needed
#endif

    // Extract pin levels from register snapshot using port masks
    inline uint8_t getSDA(uint32_t sdaPortMask) const { return (data & sdaPortMask) != 0; }
    inline uint8_t getSCL(uint32_t sclPortMask) const { return (data & sclPortMask) != 0; }
};

// I2C Reserved Addresses (7-bit)
enum I2CReservedAddr
{
    I2C_GENERAL_CALL = 0x00,
    I2C_CBUS = 0x01,
    I2C_RESERVED_2 = 0x02,
    I2C_RESERVED_3 = 0x03,
    I2C_RESERVED_4 = 0x04,
    I2C_RESERVED_5 = 0x05,
    I2C_RESERVED_6 = 0x06,
    I2C_RESERVED_7 = 0x07,
    // Valid address range: 0x08 - 0x77
    // 10-bit reserved range: 0x78 - 0x7B
    I2C_10BIT_RESERVED_START = 0x78,
    I2C_10BIT_RESERVED_END = 0x7B,
    // High-byte reserved: 0xF0 - 0xFF
    I2C_RESERVED_HIGH_START = 0xF0,
    I2C_RESERVED_HIGH_END = 0xFF
};

// State machine for I2C monitoring
enum I2CState
{
    IDLE,
    START_DETECTED,
    RECEIVING_ADDRESS,
    RECEIVING_DATA,
    ACK_NACK,
    STOP_DETECTED
};

class I2CMonitor
{
  public:
    // Public for callback access
    volatile uint8_t slaveTxValue;
    volatile bool useColors;

  private:
    // ISR-accessible members
    uint8_t sdaPin;
    uint8_t sclPin;
    uint8_t portGroup; // PORT group index (0=PA, 1=PB)
    // Direct port access for fast GPIO reads in ISR
    uint32_t sdaPortMask;
    uint32_t sclPortMask;
    volatile uint32_t *portInReg; // Single port register for both pins
    volatile EdgeEvent edgeBuffer[EDGE_BUFFER_SIZE];
    volatile uint16_t edgeWriteIdx;
    volatile uint16_t edgeReadIdx;
    volatile bool lastSDA;
    volatile bool lastSCL;
    volatile bool stopCondition;
    volatile uint32_t sclTicks = 0;
    volatile uint32_t sdaTicks = 0;

    // Edge capture buffer and state
    volatile I2CState state;
    volatile uint8_t currentByte;
    volatile uint16_t currentAddress; // For 10-bit addresses
    volatile uint8_t bitCount;
    volatile bool isAddressByte;            // Track if we're reading an address byte
    volatile bool is10BitAddress;           // Track if address is 10-bit
    volatile bool is10BitAddressSecondByte; // Waiting for second byte of 10-bit address
    volatile uint8_t readWriteBit;          // Track R/W bit (0=Write, 1=Read)

    // Clock stretching detection
    volatile uint32_t sclLowStartTime;
    volatile bool clockStretching;

    // Bus state tracking
    volatile bool busBusy;
    volatile uint32_t lastBusActivity;

    // Arbitration loss tracking
    volatile bool arbitrationLoss;

    // Timeout tracking
    volatile uint32_t lastActivity;
    static const uint32_t BUS_TIMEOUT_MS = 5000;
    static const uint32_t CLOCK_STRETCH_THRESHOLD_MS = 100;

    // Slave mode tracking
    volatile bool slaveMode;
    volatile uint8_t slaveAddress;

#ifndef UNIT_TEST
    // Error and statistics tracking
    volatile uint32_t errorCount;
    volatile uint32_t byteCount;
    volatile uint32_t transactionCount;
    volatile uint32_t addressCount;
    volatile uint32_t nackCount;
    volatile uint32_t ackCount;

    bool hasEdge();
#endif /* UNIT_TEST */

    bool isReservedAddress(uint8_t addr);
    EdgeEvent getNextEdge();
    void reportAddress(uint8_t firstByte);
    void reportReadWrite(uint8_t bit);
    void printStatistics();

  public:
    I2CMonitor(uint8_t sda = PIN_WIRE_SDA, uint8_t scl = PIN_WIRE_SCL);

#ifdef UNIT_TEST
    // Error and statistics tracking
    volatile uint32_t errorCount;
    volatile uint32_t byteCount;
    volatile uint32_t transactionCount;
    volatile uint32_t addressCount;
    volatile uint32_t nackCount;
    volatile uint32_t ackCount;

    // Test accessors for edge buffer manipulation
    EdgeEvent *getEdgeBuffer() { return (EdgeEvent *) edgeBuffer; }
    volatile uint16_t &getEdgeWriteIdx() { return edgeWriteIdx; }
    volatile uint16_t &getEdgeReadIdx() { return edgeReadIdx; }

    void clearEdgeBuffer() { edgeReadIdx = edgeWriteIdx; }

    bool hasEdge();
#endif /* UNIT_TEST */

    // ISR handler methods - inline for minimum overhead
    // Read port register once, write it, move on - minimal ISR complexity
    inline void onPinChange()
    {
        edgeBuffer[edgeWriteIdx].data = *portInReg;
        edgeWriteIdx = (edgeWriteIdx + 1) & (EDGE_BUFFER_SIZE - 1);
    }

    void begin();

    // Call this in loop()
    void update();

    void printStats();
    void reset();

    // Slave mode methods
    void startSlave(uint8_t addr, uint8_t txValue = 0x00);
    void stopSlave();
    bool isSlaveMode() const { return slaveMode; }

    // Test accessors (read-only)
    uint32_t getAckCount() const { return ackCount; }
    uint32_t getNackCount() const { return nackCount; }
    uint32_t getByteCount() const { return byteCount; }
    uint32_t getTransactionCount() const { return transactionCount; }
    uint32_t getAddressCount() const { return addressCount; }
    uint16_t getCurrentAddress() const { return currentAddress; }

    // Color control
    void setColors(bool enable) { useColors = enable; }
    bool colorsEnabled() const { return useColors; }
};
