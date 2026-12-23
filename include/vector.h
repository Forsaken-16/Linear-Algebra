#ifndef VECTOR_H
#define VECTOR_H

#include <string>
#include <vector>
#include <stdexcept>

class Vector {
    int d;
    std::vector<double> data;

public:
    Vector(int d);
    Vector(const std::vector<double>& data);
    int dimensions() const;
    double get(int col) const;
    void set(double val, int column);
    void print_vector(int start = 0, int end = -1) const;
    void addmul(std::string operation, int col, double num);
};

#endif
