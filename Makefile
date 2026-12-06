CXX ?= g++
CXXFLAGS ?= -std=c++20 -O2 -Wall -Wextra -Wpedantic
.PHONY: all test clean
all: itch_reader
test: test_itch
	./test_itch
itch_reader: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o itch_reader
test_itch: test.cpp main.cpp
	$(CXX) $(CXXFLAGS) test.cpp -o test_itch
clean:
	rm -f itch_reader test_itch
