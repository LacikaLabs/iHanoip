#ifndef IHGPU_CPP_HPP
#define IHGPU_CPP_HPP

#include "ihgpu/ihgpu.h"

namespace ihanoip::gpu {

/* Small C++ wrapper around the stable C interface. */
class DeviceQuery {
public:
    ihgpu_status_t query(ihgpu_device_info_t &info) const {
        return ihgpu_query_device(&info);
    }
};

} // namespace ihanoip::gpu

#endif
