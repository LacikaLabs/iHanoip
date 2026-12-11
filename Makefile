PYTHON ?= python3
CC ?= clang
CXX ?= clang++
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
CXXFLAGS ?= -std=c++11 -Wall -Wextra -Werror -pedantic -O2
MAKE ?= make
HOST_TEST := build/host/test_core
WCN3990_CPP_TEST := build/host/test_wcn3990_cpp
WCN3990_CPP_DIR := drivers/network/wifi/qualcomm/wcn3990/xnu
WCN3990_CPP_SOURCES := $(WCN3990_CPP_DIR)/IHWCN3990Memory.cpp $(WCN3990_CPP_DIR)/IHWCN3990Interrupts.cpp $(WCN3990_CPP_DIR)/IHWCN3990Firmware.cpp $(WCN3990_CPP_DIR)/IHWCN3990Transport.cpp $(WCN3990_CPP_DIR)/IHWCN3990Device.cpp tests/test_wcn3990_cpp.cpp
CORE_SOURCES := kernel/core/ih_memory.c boot/ih_boot.c drivers/core/ih_driver.c drivers/display/ih_display.c drivers/input/touch/ih_touch.c drivers/network/wifi/ih_wifi.c drivers/network/wifi/qualcomm/wcn3990/ih_wcn3990.c drivers/network/wifi/qualcomm/wcn3990/ih_wcn3990_xnu.c drivers/gpu/adreno/a618/ih_adreno618.c tests/test_core.c

.PHONY: all check test test-wcn3990-cpp gpu clean
all: check test gpu

check:
	$(PYTHON) tools/python/check_device.py

$(HOST_TEST): $(CORE_SOURCES)
	mkdir -p build/host
	$(CC) $(CFLAGS) -o $@ $(CORE_SOURCES)

$(WCN3990_CPP_TEST): $(WCN3990_CPP_SOURCES)
	mkdir -p build/host
	$(CXX) $(CXXFLAGS) -o $@ $(WCN3990_CPP_SOURCES)

test-wcn3990-cpp: $(WCN3990_CPP_TEST)
	./$(WCN3990_CPP_TEST)

test: $(HOST_TEST) $(WCN3990_CPP_TEST)
	./$(HOST_TEST)
	./$(WCN3990_CPP_TEST)

gpu:
	$(MAKE) -C gpu

clean:
	rm -rf build
	$(MAKE) -C gpu clean
