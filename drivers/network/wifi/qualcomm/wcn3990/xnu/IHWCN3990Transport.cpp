#include "IHWCN3990Transport.hpp"

IHWCN3990Transport::IHWCN3990Transport()
    : fStopFunction(0), fContext(0), fRunning(false)
{
}

bool
IHWCN3990Transport::start(const IHWCN3990Memory &memory,
                          const IHWCN3990Interrupts &interrupts,
                          const IHWCN3990Firmware &firmware,
                          StartFunction startFunction,
                          StopFunction stopFunction,
                          void *context)
{
    if (fRunning || !memory.isValidated() ||
        !interrupts.isValidated() || !firmware.isReady() ||
        startFunction == 0 || stopFunction == 0) {
        return false;
    }

    if (!startFunction(context)) {
        return false;
    }

    fStopFunction = stopFunction;
    fContext = context;
    fRunning = true;
    return true;
}

void
IHWCN3990Transport::stop()
{
    if (fRunning && fStopFunction != 0) {
        fStopFunction(fContext);
    }

    fStopFunction = 0;
    fContext = 0;
    fRunning = false;
}

bool
IHWCN3990Transport::isRunning() const
{
    return fRunning;
}
