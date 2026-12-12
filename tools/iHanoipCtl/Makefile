CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS ?= -Iinclude
TARGET ?= ihanoipctl
all: $(TARGET)
$(TARGET): src/main.c include/ihanoipctl.h
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c -o $@
test: $(TARGET)
	./$(TARGET) self-test
	./$(TARGET) profiles
clean:
	rm -f $(TARGET) $(TARGET).exe
.PHONY: all test clean
