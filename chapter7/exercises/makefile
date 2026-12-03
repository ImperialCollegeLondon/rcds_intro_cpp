# This makefile contains the instructions for compiling all programs of Chapter 7

# Improvements over previous chapters:
#   - CXX and CXXFLAGS variables: change compiler or flags in one single place
#   - -std=c++17 enables modern C++, -Wall shows all common warnings
#   - PROGRAMS variable: the list of programs is written only once, used by all and clean
#   - rm -f: clean does not fail if some program was not compiled
#   - .PHONY: tells make that all and clean are not files

# C++ compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall

# All programs to be generated
PROGRAMS = stack_heap value_reference data_array program1 program2

all: $(PROGRAMS)

# Theory examples
stack_heap: stack_heap.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

value_reference: value_reference.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

data_array: data_array.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

# Exercises (program1 is also recompiled when rectangle.hpp changes)
program1: exercise1.cpp rectangle.hpp
	$(CXX) $(CXXFLAGS) $< -o $@

program2: exercise2.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f $(PROGRAMS)

.PHONY: all clean
