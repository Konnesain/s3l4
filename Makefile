CXXFLAGS := -Wall -Wextra -std=c++20

all: z1 z2 z3

z1: z1.o
	g++ $(CXXFLAGS) z1.o -o z1

z1.o: z1.cpp
	g++ $(CXXFLAGS) z1.cpp -c -o z1.o

z2: z2.o
	g++ $(CXXFLAGS) z2.o -o z2

z2.o: z2.cpp
	g++ $(CXXFLAGS) z2.cpp -c -o z2.o

z3: z3.o
	g++ $(CXXFLAGS) z3.o -o z3

z3.o: z3.cpp
	g++ $(CXXFLAGS) z3.cpp -c -o z3.o

clean:
	rm -rf z1 z2 z3 z2log.txt *.o