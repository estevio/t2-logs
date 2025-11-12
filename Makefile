CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O0 -Iinclude

SRC_DIR = src
SRC_FILES = $(wildcard $(SRC_DIR)/*.cpp)

all: main

main: $(SRC_FILES)
	$(CXX) $(CXXFLAGS) -o main.exe $^

clean:
	if exist main.exe del main.exe
	if exist test.exe del test.exe

.PHONY: all clean