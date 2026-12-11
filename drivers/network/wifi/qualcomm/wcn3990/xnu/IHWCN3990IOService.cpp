#include "IHWCN3990IOService.hpp"

#include <IOKit/IOLib.h>

OSDefineMetaClassAndStructors(IHWCN3990IOService, IOService)

IOService *
IHWCN3990IOService::probe(IOService *provider, SInt32 *score)
{
    if (provider == nullptr) {
        return nullptr;
    }

    /*
     * Do not claim a match based only on a generic IOService provider.
     * The board's exact ICNSS compatible string/personality still needs to
     * be confirmed from the XT2135-2 device tree before publishing a match.
     */
    return IOService::probe(provider, score);
}

bool
IHWCN3990IOService::start(IOService *provider)
{
    if (provider == nullptr) {
        return false;
    }

    fMemoryRangeCount = 0;
    fInterruptType = 0;
    fResourcesValidated = false;

    if (!IOService::start(provider)) {
        return false;
    }

    /*
     * These are provider-published IOKit resources, not hard-coded physical
     * addresses. We only validate their presence here; no mapping occurs.
     */
    fMemoryRangeCount = provider->getDeviceMemoryCount();
    if (fMemoryRangeCount == 0) {
        IOLog("iHanoip WCN3990: provider has no published memory ranges\n");
        IOService::stop(provider);
        return false;
    }

    if (provider->getInterruptType(0, &fInterruptType) != kIOReturnSuccess) {
        IOLog("iHanoip WCN3990: provider has no usable interrupt source 0\n");
        fMemoryRangeCount = 0;
        IOService::stop(provider);
        return false;
    }

    fResourcesValidated = true;
    IOLog("iHanoip WCN3990: provider resources present (%u memory ranges)\n",
          (unsigned)fMemoryRangeCount);

    /*
     * Deliberately do not start the portable lifecycle yet: power, firmware,
     * and transport callbacks are not backed by verified platform operations.
     */
    return true;
}

void
IHWCN3990IOService::stop(IOService *provider)
{
    fResourcesValidated = false;
    fMemoryRangeCount = 0;
    fInterruptType = 0;

    IOService::stop(provider);
}
