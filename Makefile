CXX ?= g++
CXXFLAGS ?= -O3 -std=c++17 -march=native -DNDEBUG

main: main.cpp
	$(CXX) $(CXXFLAGS) -o main main.cpp

clean:
	rm -f main
