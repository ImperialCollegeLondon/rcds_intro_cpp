# This makefile contains the instructions for compiling all programs of Chapter 8
# Improvements over previous chapters:
#   - CXX and CXXFLAGS variables: change compiler or flags in one single place
#   - -std=c++17 enables modern C++, -Wall shows all common warnings
#   - PROGRAMS variable: the list of programs is written only once, used by all and clean
#   - rm -f: clean does not fail if some program was not compiled
#   - clean also removes the histogram files written by the programs
#   - .PHONY: tells make that all and clean are not files

# C++ compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall

# All programs to be generated
PROGRAMS = read_unknown statistics histogram program1 program2

# Output files written by the programs
OUTPUTS = histogram.dat histogram_gravity.dat histogram_higgs.dat

all: $(PROGRAMS)

# Theory examples
read_unknown: read_unknown.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

statistics: statistics.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

histogram: histogram.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

# Exercises
program1: exercise1.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

program2: exercise2.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f $(PROGRAMS) $(OUTPUTS)

.PHONY: all clean
