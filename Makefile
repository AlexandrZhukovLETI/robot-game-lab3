CXX ?= c++
CPPFLAGS += -Isrc
CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic -MMD -MP

CORE_SOURCES := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
CORE_OBJECTS := $(patsubst src/%.cpp,build/%.o,$(CORE_SOURCES))
TEST_OBJECTS := build/CampaignTests.o build/TestSuite.o build/MovementAudit.o build/Lab2Tests.o build/test_main.o

.PHONY: all test clean
all: robot_game

robot_game: $(CORE_OBJECTS) build/main.o
	$(CXX) $(LDFLAGS) $^ -o $@

robot_tests: $(CORE_OBJECTS) $(TEST_OBJECTS)
	$(CXX) $(LDFLAGS) $^ -o $@

build/%.o: src/%.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build/CampaignTests.o: tests/CampaignTests.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build/Lab2Tests.o: tests/Lab2Tests.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build/MovementAudit.o: tests/MovementAudit.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build/TestSuite.o: tests/TestSuite.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build/test_main.o: tests/main.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build:
	mkdir -p build

test: robot_tests
	./robot_tests

clean:
	rm -rf build robot_game robot_tests

-include $(wildcard build/*.d)
