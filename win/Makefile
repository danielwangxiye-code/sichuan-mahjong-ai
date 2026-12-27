CXX = clang++
CXXFLAGS = -std=c++20 -g -Wall -Wextra

.PHONY: all run
all: main

main: main.cpp Makefile
	$(CXX) $(CXXFLAGS) main.cpp -o main

run: main
	@./main
