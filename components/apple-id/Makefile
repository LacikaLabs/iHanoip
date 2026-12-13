CC ?= clang
CLANG ?= clang
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
BUILD_DIR ?= ../../build/host
TEST_BIN := $(BUILD_DIR)/test_apple_id
SOURCES := src/ih_apple_id.c src/ih_storefront.c src/ih_account.c \
           src/inject_store.c src/inject_mescal.m \
           services/ih_store_service.c services/ih_auth_service.c \
           tests/test_apple_id.c

.PHONY: all test objc-check clean
all: test objc-check

$(TEST_BIN): $(SOURCES)
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -x c src/ih_apple_id.c src/ih_storefront.c \
	  src/ih_account.c src/inject_store.c src/inject_mescal.m \
	  services/ih_store_service.c services/ih_auth_service.c \
	  tests/test_apple_id.c -o $@

test: $(TEST_BIN)
	./$(TEST_BIN)

objc-check:
	$(CLANG) -std=c11 -Wall -Wextra -Werror -fsyntax-only -x objective-c \
	  -I include src/inject_mescal.m

clean:
	rm -f $(TEST_BIN)
