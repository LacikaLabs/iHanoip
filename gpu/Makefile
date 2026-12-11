CC ?= clang
CXX ?= clang++
AR ?= llvm-ar
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -O2
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Werror -O2
CPPFLAGS += -Iinclude

BUILD_DIR := build
OBJECT := $(BUILD_DIR)/ihgpu.o
LIBRARY := $(BUILD_DIR)/libihgpu.a

.PHONY: all clean
all: $(LIBRARY)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(OBJECT): src/core/ihgpu.c include/ihgpu/ihgpu.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(LIBRARY): $(OBJECT)
	$(AR) rcs $@ $^

clean:
	rm -rf $(BUILD_DIR)
