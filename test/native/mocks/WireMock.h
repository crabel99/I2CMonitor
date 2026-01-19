#pragma once
#include <cstddef>
#include <cstdint>

// Minimal Wire mock for native testing
class WireMock
{
  public:
    uint8_t read() { return 0; }
    size_t write(uint8_t) { return 1; }
    void begin(uint8_t) {}
    void end() {}
    void onReceive(void (*)(int)) {}
    void onRequest(void (*)()) {}
};

static WireMock Wire;
