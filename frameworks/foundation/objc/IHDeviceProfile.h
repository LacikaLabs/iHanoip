#ifndef IH_DEVICE_PROFILE_OBJC_H
#define IH_DEVICE_PROFILE_OBJC_H

#ifdef __OBJC__
@interface IHDeviceProfile
+ (const char *)codename;
+ (const char *)manufacturer;
+ (const char *)model;
+ (const char *)darwinTarget;
@end
#endif

#endif
