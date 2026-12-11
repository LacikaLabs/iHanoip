PYTHON ?= python3
MAKE ?= make

.PHONY: all gpu check clean
all: check gpu

check:
	$(PYTHON) tools/python/check_device.py

gpu:
	$(MAKE) -C gpu

clean:
	$(MAKE) -C gpu clean
