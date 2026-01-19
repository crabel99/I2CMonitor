#pragma once

#include "I2CMonitor.h"

#include <Arduino.h>
#include <unity_fixture.h>

namespace PinI2CTest
{
// Pins used to synthesize I2C on device for tests
// Monitor reads from D20(SDA) and D21(SCL) as inputs with interrupts
// Test drives D11(SDA_OUT) and D12(SCL_OUT) as outputs
// Physically wire: D9->D11, D10->D12 on the board
static const uint8_t DRIVER_SDA_PIN = 11; // Output to drive signal
static const uint8_t DRIVER_SCL_PIN = 12; // Output to drive signal

// Lazy-initialize monitor bound to test pins
static I2CMonitor *g_embeddedMonitor = nullptr;

// Direct register access for fast GPIO - initialized in getMonitor()
static uint32_t sdaPortMask = 0;
static uint32_t sclPortMask = 0;
static volatile uint32_t *sdaOutReg = nullptr;
static volatile uint32_t *sclOutReg = nullptr;

inline I2CMonitor &getMonitor()
{
    if (!g_embeddedMonitor)
    {
        // Initialize register pointers and masks
        sdaPortMask = (1ul << g_APinDescription[DRIVER_SDA_PIN].ulPin);
        sclPortMask = (1ul << g_APinDescription[DRIVER_SCL_PIN].ulPin);
        sdaOutReg = &PORT->Group[g_APinDescription[DRIVER_SDA_PIN].ulPort].OUT.reg;
        sclOutReg = &PORT->Group[g_APinDescription[DRIVER_SCL_PIN].ulPort].OUT.reg;

        // Monitor reads interrupts on SDA/SCL input pins
        g_embeddedMonitor = new I2CMonitor(PIN_WIRE_SDA, PIN_WIRE_SCL);
        g_embeddedMonitor->begin();

        // Test drives D11/D12 as outputs (wired to D20/D21)
        pinMode(DRIVER_SDA_PIN, OUTPUT);
        pinMode(DRIVER_SCL_PIN, OUTPUT);
        digitalWrite(DRIVER_SDA_PIN, HIGH);
        digitalWrite(DRIVER_SCL_PIN, HIGH);
        delay(1);

        // Clear any initialization edges from the buffer
        g_embeddedMonitor->clearEdgeBuffer();
    }
    return *g_embeddedMonitor;
}

inline void setSDA(uint8_t level)
{
    if (level)
        *sdaOutReg |= sdaPortMask;
    else
        *sdaOutReg &= ~sdaPortMask;
}

inline void setSCL(uint8_t level)
{
    if (level)
        *sclOutReg |= sclPortMask;
    else
        *sclOutReg &= ~sclPortMask;
}
inline void clockBit(uint8_t bit)
{
    // SDA changes while SCL LOW, then clock HIGH -> LOW
    setSCL(LOW);
    setSDA(bit ? HIGH : LOW);
    setSCL(HIGH);
    setSCL(LOW);
}

inline void start()
{
    // START: SDA falls while SCL is HIGH
    setSCL(HIGH);
    setSDA(HIGH);
    setSDA(LOW);
    setSCL(LOW);
}

inline void stop()
{
    // STOP: SDA rises while SCL is HIGH
    setSDA(LOW);
    setSCL(HIGH);
    setSDA(HIGH);
}

inline void address(uint8_t addr7, bool read)
{
    uint8_t byte = uint8_t((addr7 << 1) | (read ? 1 : 0));
    for (int i = 7; i >= 0; --i)
        clockBit((byte >> i) & 0x01);
}

inline void ack()
{
    // ACK: SDA LOW during ACK clock
    setSDA(LOW);
    setSCL(HIGH);
    setSCL(LOW);
}

inline void nack()
{
    // NACK: SDA HIGH during ACK clock
    setSDA(HIGH);
    setSCL(HIGH);
    setSCL(LOW);
}

inline void address10(uint16_t addr10, bool read)
{
    uint8_t firstByte = 0xF0 | ((addr10 >> 8) << 1) | (read ? 1 : 0);
    uint8_t secondByte = addr10 & 0xFF;
    for (int i = 7; i >= 0; --i)
        clockBit((firstByte >> i) & 0x01);
    ack();
    for (int i = 7; i >= 0; --i)
        clockBit((secondByte >> i) & 0x01);
}

inline void writeBytes(const uint8_t *bytes, size_t len, bool success)
{
    for (size_t i = 0; i < len; ++i)
    {
        uint8_t b = bytes[i];
        for (int j = 7; j >= 0; --j)
            clockBit((b >> j) & 0x01);
        if (success)
            ack();
        else
        {
            nack();
            break;
        }
    }
}

inline void readBytes(const uint8_t *bytes, size_t len, bool nackLast)
{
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
} // namespace PinI2CTest
