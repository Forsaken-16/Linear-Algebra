#include "Vector.h"

Vector::Vector(int dimensions)
    : d(dimensions), data(std::vector<double>(d))
{}

int Vector::dimensions() const { return d; }

double Vector::get(int column) const {
    if (column < 0 || column >= d)
        throw std::out_of_range("column index out of bounds");
    return data[column];
}

void Vector::set(double val, int column) {
    if (column < 0 || column >= d)
        throw std::out_of_range("column index out of bounds");
    data[column] = val;
}
