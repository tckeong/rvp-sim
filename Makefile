CXX = c++
CPPFLAGS += -Iinclude
CXXFLAGS = -std=c++23 -Wall -Wextra -Wpedantic -O2 -g
BUILD_DIR = build

PROGRAM := $(BUILD_DIR)/rvp-sim
SOURCES := $(wildcard src/*.cpp)
CORE_OBJECTS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(filter-out src/main.cpp,$(SOURCES)))
OBJECTS := $(BUILD_DIR)/src/main.o $(CORE_OBJECTS)

# Each test_*.cpp supplies its own main() and links against the simulator modules.
TEST_SOURCES := $(wildcard tests/test_*.cpp)
TEST_OBJECTS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(TEST_SOURCES))
TEST_BINS := $(TEST_OBJECTS:.o=)
DEPS := $(OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d)

.DEFAULT_GOAL := all
.DELETE_ON_ERROR:
.PHONY: all run test sanitize clean help

all: $(PROGRAM)

$(PROGRAM): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/tests/test_%: $(BUILD_DIR)/tests/test_%.o $(CORE_OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

# Keep test objects so subsequent builds can reuse them.
.SECONDARY: $(TEST_OBJECTS)

run: $(PROGRAM)
	./$(PROGRAM) $(ARGS)

test: $(TEST_BINS)
	@if [ -z "$(strip $(TEST_BINS))" ]; then \
		echo 'No tests found: add tests/test_*.cpp with a main() function.' >&2; \
		exit 1; \
	fi
	@set -e; for test in $(TEST_BINS); do echo "Running $$test"; ./$$test; done

# Separate objects prevent sanitizer builds from mixing with ordinary builds.
sanitize:
	$(MAKE) BUILD_DIR=$(BUILD_DIR)/sanitize \
		CXXFLAGS='$(CXXFLAGS) -O1 -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all' \
		LDFLAGS='$(LDFLAGS) -fsanitize=address,undefined' test

clean:
	$(RM) -r -- $(BUILD_DIR)

help:
	@echo 'make           Build build/rvp-sim (requires src/main.cpp)'
	@echo 'make run       Run the simulator; pass arguments with ARGS="..."'
	@echo 'make test      Build and run each tests/test_*.cpp program'
	@echo 'make sanitize  Run tests with AddressSanitizer and UndefinedBehaviorSanitizer'
	@echo 'make clean     Remove the build directory'
	@echo 'After changing compiler or flags, run make clean before rebuilding.'

-include $(DEPS)
