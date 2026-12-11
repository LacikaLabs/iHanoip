#ifndef IH_WCN3990_IOKIT_SERVICE_HPP
#define IH_WCN3990_IOKIT_SERVICE_HPP

#include <IOKit/IOService.h>
#include "IHWCN3990Device.hpp"

/*
 * XNU IOKit provider shell for the Qualcomm ICNSS platform service.
 *
 * The service validates provider-published resources and passes their counts
 * to the C++ device coordinator. It does not activate the radio or access
 * hardware until board-specific operations are verified and supplied.
 */
class IHWCN3990IOService : public IOService
{
    OSDeclareDefaultStructors(IHWCN3990IOService)

public:
    IOService *probe(IOService *provider, SInt32 *score) override;
    bool start(IOService *provider) override;
    void stop(IOService *provider) override;

private:
    IHWCN3990Device fDevice;
    UInt32 fMemoryRangeCount;
    UInt32 fInterruptCount;
    bool fResourcesValidated;
};

#endif
