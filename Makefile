# Build without CMake: `make`, `make test`, `make check`, `make clean`.
# Another compiler: `make CXX=clang++ BUILD=build-clang`.
CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic-errors
CPPFLAGS += -Iinclude -Ilib/Core
BUILD ?= build

CORE_SOURCES := $(wildcard lib/Core/*.cpp lib/Core/*/*.cpp lib/Core/*/*/*.cpp)
CORE_OBJECTS := $(CORE_SOURCES:%.cpp=$(BUILD)/%.o)
TEST_SOURCES := $(wildcard tests/*.cpp)
TEST_OBJECTS := $(TEST_SOURCES:%.cpp=$(BUILD)/%.o)

all: main

main: $(BUILD)/main
	cp $(BUILD)/main main

$(BUILD)/main: $(CORE_OBJECTS) $(BUILD)/tools/cli/main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD)/unit_tests: $(CORE_OBJECTS) $(TEST_OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -lgtest -lgtest_main -pthread -o $@

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

test: $(BUILD)/unit_tests
	./$(BUILD)/unit_tests

check:
	sh tools/check_rules.sh

run: main
	./main

clean:
	rm -rf $(BUILD) main

-include $(CORE_OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d) $(BUILD)/tools/cli/main.d

.PHONY: all main test check run clean
