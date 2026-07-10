CXX = g++
CXXFLAGS = -std=c++17 -Wall

program: main.o Matrix.o Vector.o
	$(CXX) $(CXXFLAGS) -o program main.o Matrix.o Vector.o

main.o: main.cpp Matrix.h Vector.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Matrix.o: Matrix.cpp Matrix.h Vector.h
	$(CXX) $(CXXFLAGS) -c Matrix.cpp

Vector.o: Vector.cpp Vector.h
	$(CXX) $(CXXFLAGS) -c Vector.cpp

clean:
	rm -f *.o program
