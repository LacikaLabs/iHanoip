#include "IHWCN3990Firmware.hpp"

IHWCN3990Firmware::IHWCN3990Firmware()
    : fReady(false)
{
}

bool
IHWCN3990Firmware::load(LoadFunction loader, void *context)
{
    fReady = false;
    if (loader == 0 || !loader(context)) {
        return false;
    }

    fReady = true;
    return true;
}

void
IHWCN3990Firmware::reset()
{
    fReady = false;
}

bool
IHWCN3990Firmware::isReady() const
{
    return fReady;
}
