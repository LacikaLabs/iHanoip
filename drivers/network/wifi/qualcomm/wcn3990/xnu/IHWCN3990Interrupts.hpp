#ifndef IH_WCN3990_INTERRUPTS_HPP
#define IH_WCN3990_INTERRUPTS_HPP

#include <stdint.h>

/*
 * Tracks provider-published interrupt resources. It does not register,
 * enable, acknowledge, or handle an interrupt.
 */
class IHWCN3990Interrupts
{
public:
    IHWCN3990Interrupts();

    bool validateProviderInterrupts(uint32_t interruptCount);
    void reset();

    uint32_t interruptCount() const;
    bool isValidated() const;

private:
    uint32_t fInterruptCount;
    bool fValidated;
};

#endif
