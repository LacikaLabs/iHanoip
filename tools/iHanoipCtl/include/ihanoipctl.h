#ifndef IHANOIPCTL_H
#define IHANOIPCTL_H
#define IH_VERSION "0.1.0"
int ih_show_profiles(void);
int ih_detect_device(void);
int ih_check_image(const char *path);
int ih_self_test(void);
#endif
