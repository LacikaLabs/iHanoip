#include "IHWCN3990Device.hpp"

IHWCN3990Device::IHWCN3990Device()
    : fPowerOff(0), fContext(0), fState(kStateOff), fPowerActive(false)
{
}

bool
IHWCN3990Device::discover(uint32_t memoryRangeCount,
                          uint32_t interruptCount)
{
    if (fState != kStateOff) {
        return false;
    }

    if (!fMemory.validateProviderRanges(memoryRangeCount) ||
        !fInterrupts.validateProviderInterrupts(interruptCount)) {
        fMemory.reset();
        fInterrupts.reset();
        fState = kStateFailed;
        return false;
    }

    fState = kStateDiscovered;
    return true;
}

bool
IHWCN3990Device::start(PowerOnFunction powerOn,
                       PowerOffFunction powerOff,
                       IHWCN3990Firmware::LoadFunction firmwareLoader,
                       IHWCN3990Transport::StartFunction transportStart,
                       IHWCN3990Transport::StopFunction transportStop,
                       void *context)
{
    if (fState != kStateDiscovered || powerOn == 0 || powerOff == 0 ||
        firmwareLoader == 0 || transportStart == 0 || transportStop == 0) {
        return false;
    }

    fPowerOff = powerOff;
    fContext = context;

    if (!powerOn(context)) {
        fState = kStateFailed;
        fPowerOff = 0;
        fContext = 0;
        return false;
    }

    fPowerActive = true;
    fState = kStatePowered;

    if (!fFirmware.load(firmwareLoader, context)) {
        rollback();
        fState = kStateFailed;
        return false;
    }
    fState = kStateFirmwareReady;

    if (!fTransport.start(fMemory, fInterrupts, fFirmware,
                          transportStart, transportStop, context)) {
        rollback();
        fState = kStateFailed;
        return false;
    }

    fState = kStateRunning;
    return true;
}

void
IHWCN3990Device::rollback()
{
    fTransport.stop();
    fFirmware.reset();

    if (fPowerActive && fPowerOff != 0) {
        fPowerOff(fContext);
    }

    fPowerActive = false;
    fPowerOff = 0;
    fContext = 0;
}

void
IHWCN3990Device::stop()
{
    if (fState == kStateRunning || fState == kStatePowered ||
        fState == kStateFirmwareReady || fState == kStateFailed) {
        rollback();
        fState = kStateDiscovered;
    }
}

void
IHWCN3990Device::reset()
{
    rollback();
    fMemory.reset();
    fInterrupts.reset();
    fFirmware.reset();
    fState = kStateOff;
}

IHWCN3990Device::State
IHWCN3990Device::state() const
{
    return fState;
}

const IHWCN3990Memory &
IHWCN3990Device::memory() const
{
    return fMemory;
}

const IHWCN3990Interrupts &
IHWCN3990Device::interrupts() const
{
    return fInterrupts;
}
