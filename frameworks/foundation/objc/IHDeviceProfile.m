#import "IHDeviceProfile.h"

/* Runtime-independent metadata shim. This intentionally avoids Foundation
 * so its Objective-C syntax can be checked on non-Apple host toolchains. */
@implementation IHDeviceProfile
+ (const char *)codename { return "hanoip"; }
+ (const char *)manufacturer { return "Motorola"; }
+ (const char *)model { return "moto g(60)"; }
+ (const char *)darwinTarget { return "Darwin 27"; }
@end
