#include "IHWCN3990Memory.hpp"

IHWCN3990Memory::IHWCN3990Memory()
    : fRangeCount(0), fValidated(false)
{
}

bool
IHWCN3990Memory::validateProviderRanges(uint32_t rangeCount)
{
    fRangeCount = rangeCount;
    fValidated = (rangeCount != 0U);
    return fValidated;
}

void
IHWCN3990Memory::reset()
{
    fRangeCount = 0U;
    fValidated = false;
}

uint32_t
IHWCN3990Memory::rangeCount() const
{
    return fRangeCount;
}

bool
IHWCN3990Memory::isValidated() const
{
    return fValidated;
}
