#include "IHDeviceProfile.hpp"
#include <cassert>

int main() {
    using ihanoip::foundation::DeviceProfile;
    const DeviceProfile target{"hanoip", "Motorola", "moto g(60)", "SM7150", "Adreno 618"};
    assert(target.is_hanoip_target());
    assert(!DeviceProfile{"redwood", "Xiaomi", "POCO X5 Pro 5G", "SM7325", "Adreno 642L"}.is_hanoip_target());
    return 0;
}
