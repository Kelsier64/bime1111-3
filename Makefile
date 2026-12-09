# Build without CMake: `make`, `make test`, `make check`, `make clean`.
# Another compiler: `make CXX=clang++ BUILD=build-clang`.
# Works in Linux/WSL and in MSYS2 on Windows. They keep separate build folders
# (build/ and build-win/) because both may build in the same project folder.
CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic-errors
CPPFLAGS += -Iinclude -Ilib/Core

ifeq ($(OS),Windows_NT)
    EXE := .exe
    BUILD ?= build-win
else
    EXE :=
    BUILD ?= build
endif

CORE_SOURCES := $(wildcard lib/Core/*.cpp lib/Core/*/*.cpp lib/Core/*/*/*.cpp)
CORE_OBJECTS := $(CORE_SOURCES:%.cpp=$(BUILD)/%.o)
TEST_SOURCES := $(wildcard tests/*.cpp)
TEST_OBJECTS := $(TEST_SOURCES:%.cpp=$(BUILD)/%.o)

all: main

main: $(BUILD)/main$(EXE)
	cp $(BUILD)/main$(EXE) main$(EXE)

$(BUILD)/main$(EXE): $(CORE_OBJECTS) $(BUILD)/tools/cli/main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD)/unit_tests$(EXE): $(CORE_OBJECTS) $(TEST_OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -lgtest -lgtest_main -pthread -o $@

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

test: $(BUILD)/unit_tests$(EXE)
	./$(BUILD)/unit_tests$(EXE)

check:
	sh tools/check_rules.sh

run: main
	./main$(EXE)

clean:
	rm -rf $(BUILD) main$(EXE)

-include $(CORE_OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d) $(BUILD)/tools/cli/main.d

.PHONY: all main test check run clean
