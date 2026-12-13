CC ?= clang
CLANG ?= clang
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
BUILD_DIR ?= ../../build/host
TEST_BIN := $(BUILD_DIR)/test_apple_id
CATALOG_TEST_BIN := $(BUILD_DIR)/test_app_store_catalog
DARWIN_PARSER_TEST_BIN := $(BUILD_DIR)/test_app_store_parser
COMMON_SOURCES := src/ih_apple_id.c src/ih_storefront.c src/ih_app_store_catalog.c src/ih_account.c \
                  src/inject_store.c src/inject_mescal.m \
                  services/ih_store_service.c services/ih_auth_service.c

.PHONY: all test objc-check darwin-check darwin-test clean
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

# These targets require macOS and the Apple Foundation framework.
$(DARWIN_PARSER_TEST_BIN): src/ih_storefront.c src/ih_app_store_catalog.c \
                            src/ih_app_store_parser.m tests/test_app_store_parser.m
	mkdir -p $(BUILD_DIR)
	$(CLANG) -fobjc-arc -Wall -Wextra -Werror -I include $^ \
	  -framework Foundation -o $@

darwin-test: $(DARWIN_PARSER_TEST_BIN)
	./$(DARWIN_PARSER_TEST_BIN)

darwin-check:
	$(CLANG) -fobjc-arc -Wall -Wextra -Werror -fsyntax-only \
	  -framework Foundation -I include src/ih_app_store_parser.m src/ih_app_store_http.m

clean:
	rm -f $(TEST_BIN) $(CATALOG_TEST_BIN) $(DARWIN_PARSER_TEST_BIN)
