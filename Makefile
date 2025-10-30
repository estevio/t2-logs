CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O0
#agregar -O2

# Directorios
SRC_DIR = src
INCLUDE_DIR = include
TEST_DIR = tests

# Targets principales
all: main

main: $(SRC_DIR)/main.cpp $(TEST_DIR)/tinsert.cpp $(SRC_DIR)/insert.cpp $(SRC_DIR)/misc.cpp $(SRC_DIR)/descend.cpp
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) $^ -o $@ -g

clean:
	rm -f main

.PHONY: all clean