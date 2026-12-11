#ifndef IH_WCN3990_TRANSPORT_HPP
#define IH_WCN3990_TRANSPORT_HPP

#include "IHWCN3990Firmware.hpp"
#include "IHWCN3990Interrupts.hpp"
#include "IHWCN3990Memory.hpp"

/*
 * Transport gate for a future verified ICNSS/QMI/Copy Engine backend.
 * No bus protocol, DMA layout, or register sequence is implemented here.
 */
class IHWCN3990Transport
{
public:
    typedef bool (*StartFunction)(void *context);
    typedef void (*StopFunction)(void *context);

    IHWCN3990Transport();

    bool start(const IHWCN3990Memory &memory,
               const IHWCN3990Interrupts &interrupts,
               const IHWCN3990Firmware &firmware,
               StartFunction startFunction,
               StopFunction stopFunction,
               void *context);
    void stop();

    bool isRunning() const;

private:
    StopFunction fStopFunction;
    void *fContext;
    bool fRunning;
};

#endif
