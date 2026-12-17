CXX := g++
CXXFLAGS := -I. -Wall -std=c++17

test: main.o
	$(CXX) $(CXXFLAGS) test/main.o -o main

main.o:
	$(CXX) $(CXXFLAGS) -c test/main.cpp -o test/main.o

clean:
	rm -f test/main.o
	rm -f main
