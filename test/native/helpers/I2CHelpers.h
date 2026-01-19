#pragma once

#include "Arduino.h"
#include "I2CMonitor.h"

#include <cstddef>
#include <cstdint>
#include <unity_fixture.h>

// Lazy-initialize monitor to avoid static initialization issues
static I2CMonitor *g_monitor = nullptr;

// Track current bus state for edge generation
static uint8_t currentSDA = HIGH;
static uint8_t currentSCL = HIGH;

inline I2CMonitor &getMonitor()
{
    if (!g_monitor)
    {
        g_monitor = new I2CMonitor(18, 19); // SDA=18, SCL=19
        g_monitor->begin();                 // Initialize masks and state
        currentSDA = HIGH;
        currentSCL = HIGH;
    }
    return *g_monitor;
}

inline void resetEdges()
{
    I2CMonitor &monitor = getMonitor();
    monitor.clearEdgeBuffer();
    currentSDA = HIGH;
    currentSCL = HIGH;
}

// Push a single edge into the monitor buffer
// pin: 0=SDA, 1=SCL
inline void pushEdge(uint8_t pin, uint8_t level)
{
    I2CMonitor &monitor = getMonitor();
    volatile uint16_t &writeIdx = monitor.getEdgeWriteIdx();
    volatile uint16_t &readIdx = monitor.getEdgeReadIdx();
    EdgeEvent *buffer = monitor.getEdgeBuffer();

    // Update the tracked state
    if (pin == 0)
        currentSDA = level;
    else
        currentSCL = level;

    // Synthesize port register: bits 16 and 19 match the monitor pins (D18=PA18, D19=PA19)
    // PA18 (SDA) is bit 18, PA19 (SCL) is bit 19 in the port register
    uint32_t portValue = 0;
    if (currentSDA)
        portValue |= (1 << 18); // PA18
    if (currentSCL)
        portValue |= (1 << 19); // PA19

    uint16_t next = (writeIdx + 1) & (EDGE_BUFFER_SIZE - 1);
    TEST_ASSERT_NOT_EQUAL_MESSAGE(readIdx, next, "Edge buffer overflow in test");
    buffer[writeIdx].data = portValue;
#ifdef CAPTURE_TIMESTAMPS
    buffer[writeIdx].timestamp = 0;
#endif
    writeIdx = next;
}

inline void clockBit(uint8_t bit)
{
    // Set SDA while SCL LOW, then clock HIGH -> LOW
    pushEdge(0, bit ? HIGH : LOW);
    pushEdge(1, HIGH);
    pushEdge(1, LOW);
}

inline void start()
{
    // Generate START without producing a STOP
    pushEdge(1, LOW);  // ensure SCL low
    pushEdge(0, HIGH); // prepare SDA high while SCL low
    pushEdge(1, HIGH); // SCL goes high
    pushEdge(0, LOW);  // SDA falls while SCL high => START
    pushEdge(1, LOW);  // SCL low to begin bit clocking
}

inline void stop()
{
    // STOP: SDA rising while SCL HIGH. Ensure a rising edge.
    pushEdge(1, LOW);  // ensure SCL low
    pushEdge(0, LOW);  // ensure SDA low
    pushEdge(1, HIGH); // SCL goes high
    pushEdge(0, HIGH); // SDA rises -> STOP
}

inline void address(uint8_t addr7, bool read)
{
    uint8_t byte = uint8_t((addr7 << 1) | (read ? 1 : 0));
    for (int i = 7; i >= 0; --i)
        clockBit((byte >> i) & 0x01);
}

inline void ack()
{
    // ACK bit: SDA LOW during ACK clock
    pushEdge(0, LOW);
    pushEdge(1, HIGH);
    pushEdge(1, LOW);
}

inline void nack()
{
    // NACK bit: SDA HIGH during ACK clock
    pushEdge(0, HIGH);
    pushEdge(1, HIGH);
    pushEdge(1, LOW);
}

inline void address10(uint16_t addr10, bool read)
{
    // 10-bit addressing: first byte is 11110XX + R/W, second byte is lower 8 bits
    uint8_t firstByte = 0xF0 | ((addr10 >> 8) << 1) | (read ? 1 : 0);
    uint8_t secondByte = addr10 & 0xFF;

    // Send first byte (11110XX + R/W)
    for (int i = 7; i >= 0; --i)
        clockBit((firstByte >> i) & 0x01);
    ack(); // ACK after first byte

    // Send second byte (lower 8 bits)
    for (int i = 7; i >= 0; --i)
        clockBit((secondByte >> i) & 0x01);
}

inline void writeBytes(const uint8_t *bytes, size_t len, bool success)
{
    if (!len)
        return;
    for (size_t i = 0; i < len; ++i)
    {
        uint8_t b = bytes[i];
        for (int j = 7; j >= 0; --j)
            clockBit((b >> j) & 0x01);
        if (success)
            ack();
        else
        {
            // NACK the first byte and stop transmitting further bytes
            nack();
            break;
        }
    }
}

inline void readBytes(const uint8_t *bytes, size_t len, bool nackLast)
{
    if (!len)
        return;
    for (size_t i = 0; i < len; ++i)
    {
        uint8_t b = bytes[i];
        for (int j = 7; j >= 0; --j)
            clockBit((b >> j) & 0x01);
        bool isLast = (i + 1 == len);
        if (isLast && nackLast)
            nack();
        else
            ack();
    }
}
