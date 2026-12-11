#include "IHWCN3990IOService.hpp"

#include <IOKit/IOLib.h>
#include <libkern/c++/OSData.h>
#include <string.h>

#define IH_WCN3990_EXPECTED_CE_INTERRUPTS 12U

OSDefineMetaClassAndStructors(IHWCN3990IOService, IOService)

static bool
ih_wcn3990_provider_is_icnss(IOService *provider)
{
    OSData *compatible;
    const char *bytes;
    const char expected[] = "qcom,icnss";
    UInt32 length;
    UInt32 offset = 0;

    compatible = OSDynamicCast(OSData, provider->getProperty("compatible"));
    if (compatible == nullptr) {
        return false;
    }

    bytes = static_cast<const char *>(compatible->getBytesNoCopy());
    length = compatible->getLength();
    if (bytes == nullptr) {
        return false;
    }

    /* Device-tree compatible may be a NUL-separated string list. */
    while (offset < length) {
        UInt32 entryLength = 0;
        while (offset + entryLength < length &&
               bytes[offset + entryLength] != '\0') {
            ++entryLength;
        }

        if (entryLength == sizeof(expected) - 1U &&
            memcmp(bytes + offset, expected, sizeof(expected) - 1U) == 0) {
            return true;
        }

        if (offset + entryLength >= length) {
            break;
        }
        offset += entryLength + 1U;
    }

    return false;
}

IOService *
IHWCN3990IOService::probe(IOService *provider, SInt32 *score)
{
    if (provider == nullptr || !ih_wcn3990_provider_is_icnss(provider)) {
        return nullptr;
    }

    return IOService::probe(provider, score);
}

bool
IHWCN3990IOService::start(IOService *provider)
{
    if (provider == nullptr ||
        !ih_wcn3990_provider_is_icnss(provider)) {
        return false;
    }

    fMemoryRangeCount = 0;
    fInterruptCount = 0;
    fResourcesValidated = false;

    if (!IOService::start(provider)) {
        return false;
    }

    /*
     * The SM6150 reference DTS describes ICNSS memory resources and twelve
     * Copy Engine interrupt entries. Validate provider publication only;
     * do not assume resource indexes are MMIO blocks or map them yet.
     */
    fMemoryRangeCount = provider->getDeviceMemoryCount();
    if (fMemoryRangeCount == 0) {
        IOLog("iHanoip WCN3990: ICNSS provider has no memory resources\n");
        IOService::stop(provider);
        return false;
    }

    for (UInt32 index = 0; index < IH_WCN3990_EXPECTED_CE_INTERRUPTS; ++index) {
        int interruptType = 0;
        if (provider->getInterruptType((int)index, &interruptType) !=
            kIOReturnSuccess) {
            IOLog("iHanoip WCN3990: ICNSS CE interrupt %u is unavailable\n",
                  (unsigned)index);
            fMemoryRangeCount = 0;
            fInterruptCount = 0;
            IOService::stop(provider);
            return false;
        }
        ++fInterruptCount;
    }

    fResourcesValidated = true;
    IOLog("iHanoip WCN3990: ICNSS resources found (%u memory ranges, %u CE interrupts)\n",
          (unsigned)fMemoryRangeCount, (unsigned)fInterruptCount);

    /*
     * Power, QMI, firmware, DMA and CE programming remain disabled until
     * their exact board-specific operations and ownership are implemented.
     */
    return true;
}

void
IHWCN3990IOService::stop(IOService *provider)
{
    fResourcesValidated = false;
    fMemoryRangeCount = 0;
    fInterruptCount = 0;

    IOService::stop(provider);
}
