#ifndef IH_ADRENO618_H
#define IH_ADRENO618_H
#include <stdbool.h>
#include <stdint.h>
typedef struct {
    const char *marketing_name;
    const char *architecture;
    bool hardware_detected;
    bool command_submission_available;
} ih_adreno_profile_t;
/* Describes the intended target only; never reports hardware as detected. */
ih_adreno_profile_t ih_adreno618_get_target_profile(void);
#endif
