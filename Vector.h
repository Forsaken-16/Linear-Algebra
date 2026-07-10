#ifndef VECTOR_H
#define VECTOR_H

#include <vector>
#include <stdexcept>

class Vector {
    int d;
    std::vector<double> data;
public:
    Vector(int dimensions);
    int dimensions() const;
    double get(int column) const;
    void set(double val, int column);
};

#endif
