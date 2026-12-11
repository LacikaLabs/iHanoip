#include "IHWCN3990IOService.hpp"

#include <IOKit/IOLib.h>
#include <libkern/c++/OSData.h>
#include <libkern/libkern.h>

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
    fDevice.reset();

    if (!IOService::start(provider)) {
        return false;
    }

    /*
     * The common SM6150 reference describes twelve CE interrupts. The exact
     * XT2135-2 resource table still needs verification before any handler is
     * registered or any resource is mapped.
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
            IOLog("iHanoip WCN3990: ICNSS interrupt %u is unavailable\n",
                  (unsigned)index);
            fMemoryRangeCount = 0;
            fInterruptCount = 0;
            IOService::stop(provider);
            return false;
        }
        ++fInterruptCount;
    }

    if (!fDevice.discover(fMemoryRangeCount, fInterruptCount)) {
        IOLog("iHanoip WCN3990: C++ device coordinator rejected provider resources\n");
        fMemoryRangeCount = 0;
        fInterruptCount = 0;
        IOService::stop(provider);
        return false;
    }

    fResourcesValidated = true;
    IOLog("iHanoip WCN3990: provider validated (%u memory ranges, %u interrupts)\n",
          (unsigned)fMemoryRangeCount, (unsigned)fInterruptCount);

    /*
     * Deliberately do not call fDevice.start(): no verified power, firmware,
     * QMI/ICNSS, DMA, or Copy Engine backend is connected yet.
     */
    return true;
}

void
IHWCN3990IOService::stop(IOService *provider)
{
    fDevice.reset();
    fResourcesValidated = false;
    fMemoryRangeCount = 0;
    fInterruptCount = 0;

    IOService::stop(provider);
}
