/**
 * I2C Monitor for SparkFun Redboard Turbo
 *
 * Monitors I2C bus activity and outputs formatted data to SerialUSB:
 * [START], [0xXX] (bytes), [ACK], [NACK], [STOP]
 *
 * Hardware: SparkFun Redboard Turbo (SAMD21)
 * Upload: JLink
 * Output: SerialUSB
 */

#include "I2CMonitor.h"

#include <Arduino.h>

I2CMonitor monitor;

void setup()
{
    digitalWrite(LED_BUILTIN, HIGH); // Turn on built-in LED to indicate setup start

    // Initialize SerialUSB
    SERIAL_PORT.begin(115200);

    // Wait for SerialUSB to be ready (optional - remove if not debugging)
    while (!SERIAL_PORT && millis() < 5000)
        delay(10);

    SERIAL_PORT.println();
    SERIAL_PORT.println("=================================");
    SERIAL_PORT.println("   I2C Bus Monitor - Ready");
    SERIAL_PORT.println("=================================");

    // Initialize I2C monitor
    monitor.begin();
    monitor.setColors(false); // Disable colors to avoid ANSI buffering issues
}

void loop()
{
    monitor.update();
    delay(10);
}
