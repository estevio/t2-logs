CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O0 -Iinclude
#agregar -O2

# Directorios
SRC_DIR = src
INCLUDE_DIR = include
TEST_DIR = tests

# Archivos fuente
SRC_FILES = $(wildcard $(SRC_DIR)/*.cpp)
TEST_FILES = $(wildcard $(TEST_DIR)/*.cpp)

# Targets principales

all: main test

main: $(SRC_FILES)
	$(CXX) $(CXXFLAGS) -o $@ $^

test: $(filter-out $(SRC_DIR)/main.cpp, $(SRC_FILES)) $(TEST_FILES)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f main test

.PHONY: all clean test