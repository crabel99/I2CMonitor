/**
 * @file main_runner.cpp
 * @brief Main runner for native Unity tests
 */

#include <Arduino.h>
#include <unity_fixture.h>

static void RunAllTests(void)
{
    RUN_TEST_GROUP(Native);
}

int main()
{
    const char *testName[] = {"Native", "-v"};
    UnityMain(2, testName, RunAllTests);
    return 0;
}
