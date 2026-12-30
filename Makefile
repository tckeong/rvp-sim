# Shortcuts for the CMake build. Sources, flags and tests are defined in CMakeLists.txt.
BUILD_DIR    := build
SANITIZE_DIR := $(BUILD_DIR)/sanitize
JOBS         ?= $(shell nproc)

.DEFAULT_GOAL := all
.PHONY: all run test sanitize clean help

all:
	cmake -S . -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR) -j $(JOBS)

run: all
	./$(BUILD_DIR)/rvp-sim $(ARGS)

test: all
	ctest --test-dir $(BUILD_DIR) --output-on-failure

# A separate directory keeps sanitizer objects apart from ordinary ones.
sanitize:
	cmake -S . -B $(SANITIZE_DIR) -DRVP_SANITIZE=ON
	cmake --build $(SANITIZE_DIR) -j $(JOBS)
	ctest --test-dir $(SANITIZE_DIR) --output-on-failure

clean:
	$(RM) -r -- $(BUILD_DIR)

help:
	@echo 'make           Configure and build build/rvp-sim with CMake'
	@echo 'make run       Run the simulator; pass arguments with ARGS="..."'
	@echo 'make test      Build, then run every tests/test_*.cpp with CTest'
	@echo 'make sanitize  Run tests with AddressSanitizer and UndefinedBehaviorSanitizer'
	@echo 'make clean     Remove the build directory'
	@echo 'Set JOBS=N to limit parallel compile jobs (default: all cores)'
