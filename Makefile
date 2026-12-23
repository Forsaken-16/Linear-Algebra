CXXFLAGS = -std=c++17 -Wall -O2 -Iinclude
BUILD = build
.PHONY: main markov vector test clean

main: tests/main.cpp src/Matrix.cpp src/vector.cpp include/Matrix.h include/vector.h
	mkdir -p $(BUILD)
	g++ $(CXXFLAGS) tests/main.cpp src/Matrix.cpp src/vector.cpp -o $(BUILD)/main

markov: applications/markov.cpp src/Matrix.cpp src/vector.cpp include/Matrix.h include/vector.h
	mkdir -p $(BUILD)
	g++ $(CXXFLAGS) applications/markov.cpp src/Matrix.cpp src/vector.cpp -o $(BUILD)/markov

vector: tests/test_vector.cpp src/vector.cpp include/vector.h
	mkdir -p $(BUILD)
	g++ $(CXXFLAGS) tests/test_vector.cpp src/vector.cpp -o $(BUILD)/vector

test: tests/test.cpp
	mkdir -p $(BUILD)
	g++ $(CXXFLAGS) tests/test.cpp -o $(BUILD)/test

clean:
	rm -rf $(BUILD)
