#ifndef IH_WCN3990_MEMORY_HPP
#define IH_WCN3990_MEMORY_HPP

#include <stdint.h>

/*
 * Resource bookkeeping only. This class deliberately does not map or access
 * device memory until the XT2135-2 resource layout has been verified.
 */
class IHWCN3990Memory
{
public:
    IHWCN3990Memory();

    bool validateProviderRanges(uint32_t rangeCount);
    void reset();

    uint32_t rangeCount() const;
    bool isValidated() const;

private:
    uint32_t fRangeCount;
    bool fValidated;
};

#endif
