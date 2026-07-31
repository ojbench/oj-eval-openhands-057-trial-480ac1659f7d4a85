CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic

main: main.cpp
	$(CXX) $(CXXFLAGS) -o $@ main.cpp

clean:
	rm -f main
