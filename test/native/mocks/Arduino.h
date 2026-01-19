#pragma once

#include "Wire.h"

// Minimal Arduino stubs for native testing
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2
#define DEC 10
#define HEX 16
#define CHANGE 1
#define FALLING 2
#define RISING 3

// SAMD21 default I2C pins
#define PIN_WIRE_SDA 20
#define PIN_WIRE_SCL 21

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef bool boolean;

// SAMD21 pin description structure stub
struct PinDescription
{
    uint8_t ulPort;
    uint8_t ulPin;
};

// Mock pin description array - initialize pins to match their PA/PB bit positions
// For simplicity, D0-D31 map to PA0-PA31 (port 0, pin = D#)
static PinDescription g_APinDescription[32] = {{0, 0},  {0, 1},  {0, 2},  {0, 3},  {0, 4},  {0, 5},  {0, 6},  {0, 7},
                                               {0, 8},  {0, 9},  {0, 10}, {0, 11}, {0, 12}, {0, 13}, {0, 14}, {0, 15},
                                               {0, 16}, {0, 17}, {0, 18}, {0, 19}, {0, 20}, {0, 21}, {0, 22}, {0, 23},
                                               {0, 24}, {0, 25}, {0, 26}, {0, 27}, {0, 28}, {0, 29}, {0, 30}, {0, 31}};

// Mock PORT structure for SAMD21
struct PortGroup
{
    struct
    {
        uint32_t reg;
    } IN;
    struct
    {
        uint32_t reg;
    } OUT;
};

struct PortStruct
{
    PortGroup Group[2];
};

static PortStruct _PORT = {};
static PortStruct *PORT = &_PORT;

// Stub functions - all no-ops for testing
inline void pinMode(uint8_t pin, uint8_t mode) {}
inline void digitalWrite(uint8_t pin, uint8_t val) {}
inline int digitalRead(uint8_t pin)
{
    return LOW;
}
inline uint8_t digitalPinToInterrupt(uint8_t pin)
{
    return pin;
}
inline void attachInterrupt(uint8_t pin, void (*isr)(void), int mode) {}
inline void detachInterrupt(uint8_t pin) {}
inline unsigned long millis()
{
    return 0;
}
inline unsigned long micros()
{
    return 0;
}
inline void delay(unsigned long ms) {}
inline void delayMicroseconds(unsigned int us) {}
