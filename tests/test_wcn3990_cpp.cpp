#include "../drivers/network/wifi/qualcomm/wcn3990/xnu/IHWCN3990Device.hpp"

#include <assert.h>
#include <stdio.h>

struct MockPlatform {
    bool powerOnResult;
    bool firmwareResult;
    bool transportStartResult;
    unsigned powerOnCalls;
    unsigned powerOffCalls;
    unsigned firmwareCalls;
    unsigned transportStartCalls;
    unsigned transportStopCalls;
};

static bool mockPowerOn(void *context)
{
    MockPlatform *mock = static_cast<MockPlatform *>(context);
    ++mock->powerOnCalls;
    return mock->powerOnResult;
}

static void mockPowerOff(void *context)
{
    MockPlatform *mock = static_cast<MockPlatform *>(context);
    ++mock->powerOffCalls;
}

static bool mockFirmwareLoad(void *context)
{
    MockPlatform *mock = static_cast<MockPlatform *>(context);
    ++mock->firmwareCalls;
    return mock->firmwareResult;
}

static bool mockTransportStart(void *context)
{
    MockPlatform *mock = static_cast<MockPlatform *>(context);
    ++mock->transportStartCalls;
    return mock->transportStartResult;
}

static void mockTransportStop(void *context)
{
    MockPlatform *mock = static_cast<MockPlatform *>(context);
    ++mock->transportStopCalls;
}

static void testSuccessfulLifecycle()
{
    IHWCN3990Device device;
    MockPlatform mock = { true, true, true, 0, 0, 0, 0, 0 };

    assert(device.state() == IHWCN3990Device::kStateOff);
    assert(device.discover(3U, 12U));
    assert(device.state() == IHWCN3990Device::kStateDiscovered);
    assert(device.memory().isValidated());
    assert(device.memory().rangeCount() == 3U);
    assert(device.interrupts().isValidated());
    assert(device.interrupts().interruptCount() == 12U);

    assert(device.start(mockPowerOn, mockPowerOff, mockFirmwareLoad,
                        mockTransportStart, mockTransportStop, &mock));
    assert(device.state() == IHWCN3990Device::kStateRunning);
    assert(mock.powerOnCalls == 1U);
    assert(mock.firmwareCalls == 1U);
    assert(mock.transportStartCalls == 1U);
    assert(mock.powerOffCalls == 0U);

    device.stop();
    assert(device.state() == IHWCN3990Device::kStateDiscovered);
    assert(mock.transportStopCalls == 1U);
    assert(mock.powerOffCalls == 1U);

    device.reset();
    assert(device.state() == IHWCN3990Device::kStateOff);
    assert(!device.memory().isValidated());
    assert(!device.interrupts().isValidated());
}

static void testRejectsMissingResources()
{
    IHWCN3990Device noMemory;
    assert(!noMemory.discover(0U, 12U));
    assert(noMemory.state() == IHWCN3990Device::kStateFailed);
    assert(!noMemory.memory().isValidated());

    IHWCN3990Device noInterrupts;
    assert(!noInterrupts.discover(3U, 0U));
    assert(noInterrupts.state() == IHWCN3990Device::kStateFailed);
    assert(!noInterrupts.interrupts().isValidated());
}

static void testFirmwareFailureRollsBackPower()
{
    IHWCN3990Device device;
    MockPlatform mock = { true, false, true, 0, 0, 0, 0, 0 };

    assert(device.discover(3U, 12U));
    assert(!device.start(mockPowerOn, mockPowerOff, mockFirmwareLoad,
                         mockTransportStart, mockTransportStop, &mock));
    assert(device.state() == IHWCN3990Device::kStateFailed);
    assert(mock.powerOnCalls == 1U);
    assert(mock.firmwareCalls == 1U);
    assert(mock.transportStartCalls == 0U);
    assert(mock.transportStopCalls == 0U);
    assert(mock.powerOffCalls == 1U);
}

static void testTransportFailureRollsBackPower()
{
    IHWCN3990Device device;
    MockPlatform mock = { true, true, false, 0, 0, 0, 0, 0 };

    assert(device.discover(3U, 12U));
    assert(!device.start(mockPowerOn, mockPowerOff, mockFirmwareLoad,
                         mockTransportStart, mockTransportStop, &mock));
    assert(device.state() == IHWCN3990Device::kStateFailed);
    assert(mock.powerOnCalls == 1U);
    assert(mock.firmwareCalls == 1U);
    assert(mock.transportStartCalls == 1U);
    assert(mock.transportStopCalls == 0U);
    assert(mock.powerOffCalls == 1U);
}

static void testPowerFailureDoesNotPowerOff()
{
    IHWCN3990Device device;
    MockPlatform mock = { false, true, true, 0, 0, 0, 0, 0 };

    assert(device.discover(3U, 12U));
    assert(!device.start(mockPowerOn, mockPowerOff, mockFirmwareLoad,
                         mockTransportStart, mockTransportStop, &mock));
    assert(device.state() == IHWCN3990Device::kStateFailed);
    assert(mock.powerOnCalls == 1U);
    assert(mock.firmwareCalls == 0U);
    assert(mock.transportStartCalls == 0U);
    assert(mock.powerOffCalls == 0U);
}

static void testRejectsInvalidStateAndCallbacks()
{
    IHWCN3990Device device;
    MockPlatform mock = { true, true, true, 0, 0, 0, 0, 0 };

    assert(!device.start(mockPowerOn, mockPowerOff, mockFirmwareLoad,
                         mockTransportStart, mockTransportStop, &mock));
    assert(!device.discover(2U, 12U));
    assert(device.discover(3U, 12U));
    assert(!device.start(0, mockPowerOff, mockFirmwareLoad,
                         mockTransportStart, mockTransportStop, &mock));
    assert(device.state() == IHWCN3990Device::kStateDiscovered);
}

int main()
{
    testSuccessfulLifecycle();
    testRejectsMissingResources();
    testFirmwareFailureRollsBackPower();
    testTransportFailureRollsBackPower();
    testPowerFailureDoesNotPowerOff();
    testRejectsInvalidStateAndCallbacks();

    puts("iHanoip WCN3990 C++ tests: PASS");
    return 0;
}
