#include "unity_config.h"

#include <debug.h>

// Implementation of Unity output functions for embedded testing
// Outputs test results via SerialRTT for J-Link debugging

extern "C"
{
    void unity_output_char(char c)
    {
        // Hardware: SerialRTT (debugger)
        SERIAL_PORT.write(c);
    }

    void unity_output_start(void)
    {
        SERIAL_PORT.begin();
    }

    void unity_output_complete(void)
    {
        SERIAL_PORT.flush();
    }
}
