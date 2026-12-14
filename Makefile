CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic

all: accumulator test_accumulator

accumulator: accumulator.cpp
	$(CXX) $(CXXFLAGS) accumulator.cpp -o accumulator

test_accumulator: test_accumulator.cpp accumulator.cpp
	$(CXX) $(CXXFLAGS) test_accumulator.cpp -o test_accumulator

test: test_accumulator
	./test_accumulator

clean:
	rm -f accumulator test_accumulator
