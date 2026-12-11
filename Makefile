PYTHON ?= python3
CC ?= clang
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
MAKE ?= make
HOST_TEST := build/host/test_core
CORE_SOURCES := kernel/core/ih_memory.c boot/ih_boot.c drivers/core/ih_driver.c drivers/display/ih_display.c drivers/input/touch/ih_touch.c drivers/network/wifi/ih_wifi.c drivers/network/wifi/qualcomm/wcn3990/ih_wcn3990.c drivers/network/wifi/qualcomm/wcn3990/ih_wcn3990_xnu.c drivers/gpu/adreno/a618/ih_adreno618.c tests/test_core.c

.PHONY: all check test gpu clean
all: check test gpu

check:
	$(PYTHON) tools/python/check_device.py

$(HOST_TEST): $(CORE_SOURCES)
	mkdir -p build/host
	$(CC) $(CFLAGS) -o $@ $(CORE_SOURCES)

test: $(HOST_TEST)
	./$(HOST_TEST)

gpu:
	$(MAKE) -C gpu

clean:
	rm -rf build
	$(MAKE) -C gpu clean
