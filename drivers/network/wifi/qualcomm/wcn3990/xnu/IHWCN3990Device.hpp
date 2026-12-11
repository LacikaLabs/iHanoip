#ifndef IH_WCN3990_DEVICE_HPP
#define IH_WCN3990_DEVICE_HPP

#include <stdint.h>

#include "IHWCN3990Firmware.hpp"
#include "IHWCN3990Interrupts.hpp"
#include "IHWCN3990Memory.hpp"
#include "IHWCN3990Transport.hpp"

class IHWCN3990Device
{
public:
    enum State {
        kStateOff = 0,
        kStateDiscovered,
        kStatePowered,
        kStateFirmwareReady,
        kStateRunning,
        kStateFailed
    };

    typedef bool (*PowerOnFunction)(void *context);
    typedef void (*PowerOffFunction)(void *context);

    IHWCN3990Device();

    bool discover(uint32_t memoryRangeCount, uint32_t interruptCount);
    bool start(PowerOnFunction powerOn,
               PowerOffFunction powerOff,
               IHWCN3990Firmware::LoadFunction firmwareLoader,
               IHWCN3990Transport::StartFunction transportStart,
               IHWCN3990Transport::StopFunction transportStop,
               void *context);
    void stop();
    void reset();

    State state() const;
    const IHWCN3990Memory &memory() const;
    const IHWCN3990Interrupts &interrupts() const;

private:
    void rollback();

    IHWCN3990Memory fMemory;
    IHWCN3990Interrupts fInterrupts;
    IHWCN3990Firmware fFirmware;
    IHWCN3990Transport fTransport;
    PowerOffFunction fPowerOff;
    void *fContext;
    State fState;
    bool fPowerActive;
};

#endif
