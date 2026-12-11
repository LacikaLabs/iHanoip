#include "ih_kernel.h"

ih_kernel_status_t ih_kernel_get_status(void)
{
    /* Hardware and XNU integration are not implemented yet. */
    return IH_KERNEL_STATUS_NOT_READY;
}

const char *ih_kernel_version(void)
{
    return "iHanoip development foundation";
}
