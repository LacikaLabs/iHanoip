PYTHON ?= python3
CC ?= clang
CXX ?= c++
CLANG ?= clang
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Werror -pedantic -O2
MAKE ?= make
HOST_TEST := build/host/test_core
CPP_TEST := build/host/test_device_profile
CORE_SOURCES := kernel/core/ih_memory.c boot/ih_boot.c drivers/core/ih_driver.c drivers/display/ih_display.c drivers/input/touch/ih_touch.c drivers/network/wifi/ih_wifi.c drivers/network/wifi/qualcomm/wcn3990/ih_wcn3990.c drivers/gpu/adreno/a618/ih_adreno618.c tests/test_core.c

.PHONY: all check test cpp-test objc-check llvm-ir gpu clean host-multilang xnu-check xnu-build
all: check test host-multilang gpu

check:
	$(PYTHON) tools/python/check_device.py
	$(PYTHON) tools/python/validate_hanoip_product.py

$(HOST_TEST): $(CORE_SOURCES)
	mkdir -p build/host
	$(CC) $(CFLAGS) -o $@ $(CORE_SOURCES)

test: $(HOST_TEST)
	./$(HOST_TEST)

$(CPP_TEST): frameworks/foundation/cpp/IHDeviceProfile.hpp frameworks/foundation/cpp/device_profile_test.cpp
	mkdir -p build/host
	$(CXX) $(CXXFLAGS) -I frameworks/foundation/cpp -o $@ frameworks/foundation/cpp/device_profile_test.cpp

cpp-test: $(CPP_TEST)
	./$(CPP_TEST)

objc-check:
	$(CLANG) -std=c11 -Wall -Wextra -Werror -fsyntax-only -x objective-c -I frameworks/foundation/objc frameworks/foundation/objc/IHDeviceProfile.m

llvm-ir:
	mkdir -p build/llvm
	$(CLANG) -std=c11 -O2 -S -emit-llvm -Idrivers/core -o build/llvm/ih_driver_registry.ll drivers/core/ih_driver.c
	grep -q 'define' build/llvm/ih_driver_registry.ll

host-multilang: cpp-test objc-check llvm-ir

# Upstream Apple XNU integration. Requires an external Darwin 27 source checkout
# and a compatible Apple SDK; this does not produce a hanoip-bootable image.
xnu-check:
	@test -n "$(XNU_SOURCE_DIR)" || (echo "Set XNU_SOURCE_DIR to a Darwin 27 XNU checkout" >&2; exit 2)
	bash kernel/xnu/check-source.sh "$(XNU_SOURCE_DIR)"

xnu-build:
	XNU_SOURCE_DIR="$(XNU_SOURCE_DIR)" SDKROOT="$(SDKROOT)" JOBS="$(JOBS)" bash kernel/xnu/build.sh

gpu:
	$(MAKE) -C gpu

clean:
	rm -rf build
	$(MAKE) -C gpu clean
