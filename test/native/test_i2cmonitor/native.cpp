/**
 * @file test_native.cpp
 * @brief I2CMonitor update() host-side test using synthetic edge buffer
 */

#include "helpers/I2CHelpers.h"

#include <cstdio>
#include <unity_fixture.h>

TEST_GROUP(Native);

TEST_SETUP(Native)
{
    // Fresh counters and synthetic edge buffer per test
    resetEdges();
    getMonitor().reset();
}

TEST_TEAR_DOWN(Native) {}

// Build a synthetic START + address + ACK + STOP transaction
static void buildTransaction(uint8_t addr7bit, bool read)
{
    start();
    address(addr7bit, read);
    ack();
    stop();
}

TEST(Native, DecodesAddressAndAck)
{
    printf("TEST RUNNING\n");
    fflush(stdout);

    // Build a transaction to address 0x3C with Read
    buildTransaction(0x3C, true);

    // Call update to process the buffered edges
    I2CMonitor &monitor = getMonitor();
    monitor.update();

    printf("UPDATE COMPLETED\n");
    fflush(stdout);

    // Verify that the monitor decoded the address correctly
    TEST_ASSERT_EQUAL_UINT32(1, monitor.getTransactionCount());
    TEST_ASSERT_EQUAL_UINT32(1, monitor.getAddressCount());
    TEST_ASSERT_EQUAL_UINT32(1, monitor.getAckCount());
    TEST_ASSERT_EQUAL_UINT32(0, monitor.getNackCount());

    printf("ASSERTIONS PASSED\n");
    fflush(stdout);
}

TEST(Native, PingAddress)
{
    printf("\n=== PING TEST ===\n");
    fflush(stdout);

    // Wire.beginTransmission(0x6f);
    // Wire.write();
    // Wire.endTransmission();
    start();
    address(0x6f, false);
    ack();
    stop();

    I2CMonitor &monitor = getMonitor();
    monitor.update();

    TEST_ASSERT_EQUAL_UINT32(1, monitor.getTransactionCount());
    TEST_ASSERT_EQUAL_UINT32(1, monitor.getAddressCount());
}

TEST(Native, ReadRequestSequence)
{
    printf("\n=== READ REQUEST TEST ===\n");
    fflush(stdout);

    // Baseline counts before sequence
    I2CMonitor &monitor = getMonitor();
    uint32_t baseTrans = monitor.getTransactionCount();
    uint32_t baseAddr = monitor.getAddressCount();

    // Write phase
    start();
    address(0x6f, false);
    ack();
    {
        uint8_t data = 0x04;
        writeBytes(&data, 1, true);
    }

    // Repeated START to switch to read
    start();
    address(0x6f, true);
    ack();

    // Read two bytes, NACK last
    {
        uint8_t rx[2] = {0x3b, 0x9f};
        readBytes(rx, 2, true);
    }

    // STOP
    stop();

    monitor.update();

    TEST_ASSERT_EQUAL_UINT32(baseTrans + 1, monitor.getTransactionCount());
    TEST_ASSERT_EQUAL_UINT32(baseAddr + 2, monitor.getAddressCount());
    printf("Read request sequence complete\n");
    fflush(stdout);
}

TEST(Native, TenBitAddressWrite)
{
    printf("\n=== 10-BIT ADDRESS TEST ===\n");
    fflush(stdout);

    // Baseline counts
    I2CMonitor &monitor = getMonitor();
    uint32_t baseTrans = monitor.getTransactionCount();
    uint32_t baseAddr = monitor.getAddressCount();

    // 10-bit address write to 0x2A5
    // First byte: 11110 + (10 >> 8) + W = 0xF4
    // Second byte: 0xA5
    start();
    address10(0x2A5, false);
    ack(); // ACK after second address byte

    // Write one data byte
    {
        uint8_t data = 0x55;
        writeBytes(&data, 1, true);
    }

    stop();

    monitor.update();

    // Should see 1 new transaction with 2 address bytes processed
    TEST_ASSERT_EQUAL_UINT32(baseTrans + 1, monitor.getTransactionCount());
    printf("10-bit address write complete\n");
    fflush(stdout);
}

TEST_GROUP_RUNNER(Native)
{
    RUN_TEST_CASE(Native, DecodesAddressAndAck);
    RUN_TEST_CASE(Native, PingAddress);
    RUN_TEST_CASE(Native, ReadRequestSequence);
    RUN_TEST_CASE(Native, TenBitAddressWrite);
}
