#include "IHWCN3990Interrupts.hpp"

IHWCN3990Interrupts::IHWCN3990Interrupts()
    : fInterruptCount(0), fValidated(false)
{
}

bool
IHWCN3990Interrupts::validateProviderInterrupts(uint32_t interruptCount)
{
    fInterruptCount = interruptCount;
    fValidated = (interruptCount != 0U);
    return fValidated;
}

void
IHWCN3990Interrupts::reset()
{
    fInterruptCount = 0U;
    fValidated = false;
}

uint32_t
IHWCN3990Interrupts::interruptCount() const
{
    return fInterruptCount;
}

bool
IHWCN3990Interrupts::isValidated() const
{
    return fValidated;
}
