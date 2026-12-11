#ifndef IH_WCN3990_IOKIT_SERVICE_HPP
#define IH_WCN3990_IOKIT_SERVICE_HPP

#include <IOKit/IOService.h>

/*
 * XNU IOKit provider shell for the Qualcomm ICNSS platform service.
 *
 * This class validates that the provider publishes memory and interrupt
 * resources. It intentionally does not map registers, enable clocks, request
 * firmware, or touch DMA until the exact SM6150 resource layout is verified.
 */
class IHWCN3990IOService : public IOService
{
    OSDeclareDefaultStructors(IHWCN3990IOService)

public:
    IOService *probe(IOService *provider, SInt32 *score) override;
    bool start(IOService *provider) override;
    void stop(IOService *provider) override;

private:
    UInt32 fMemoryRangeCount;
    UInt32 fInterruptCount;
    bool fResourcesValidated;
};

#endif
