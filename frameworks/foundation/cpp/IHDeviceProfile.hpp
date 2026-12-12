#ifndef IH_DEVICE_PROFILE_HPP
#define IH_DEVICE_PROFILE_HPP

#include <string>
#include <string_view>

namespace ihanoip::foundation {

struct DeviceProfile final {
    std::string codename;
    std::string manufacturer;
    std::string model;
    std::string soc;
    std::string gpu;

    [[nodiscard]] bool is_hanoip_target() const noexcept {
        return codename == "hanoip" && manufacturer == "Motorola";
    }
};

inline constexpr std::string_view kDarwinTarget = "Darwin 27";

} // namespace ihanoip::foundation

#endif
