CC ?= clang
CLANG ?= clang
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
BUILD_DIR ?= ../../build/host
TEST_BIN := $(BUILD_DIR)/test_apple_id
CATALOG_TEST_BIN := $(BUILD_DIR)/test_app_store_catalog
COMMON_SOURCES := src/ih_apple_id.c src/ih_storefront.c src/ih_app_store_catalog.c src/ih_account.c \
                  src/inject_store.c src/inject_mescal.m \
                  services/ih_store_service.c services/ih_auth_service.c

.PHONY: all test objc-check clean
all: test objc-check

$(TEST_BIN): $(COMMON_SOURCES) tests/test_apple_id.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -x c $(COMMON_SOURCES) tests/test_apple_id.c -o $@

$(CATALOG_TEST_BIN): src/ih_storefront.c src/ih_app_store_catalog.c tests/test_app_store_catalog.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -x c $^ -o $@

test: $(TEST_BIN) $(CATALOG_TEST_BIN)
	./$(TEST_BIN)
	./$(CATALOG_TEST_BIN)

objc-check:
	$(CLANG) -std=c11 -Wall -Wextra -Werror -fsyntax-only -x objective-c \
	  -I include src/inject_mescal.m

clean:
	rm -f $(TEST_BIN) $(CATALOG_TEST_BIN)
