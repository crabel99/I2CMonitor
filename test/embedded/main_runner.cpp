#include <Arduino.h>
#include <unity_fixture.h>

static void RunAllTests(void)
{
    RUN_TEST_GROUP(I2CMonitor);
}

void setup()
{
    const char *testName[] = {"I2CMonitor", "-v"};
    UnityMain(2, testName, RunAllTests);
}

void loop() {}
