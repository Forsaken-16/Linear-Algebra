#include <stdexcept>
#include <vector>
#include "vector.h"
#include <iostream>

Vector::Vector(int dimensions)
: d(dimensions), data(std::vector<double>(d))
{}

Vector::Vector(const std::vector<double> &data)
: d(data.size()), data(data)
{}

int Vector::dimensions() const { return d; }

double Vector::get(int col) const {
    if (col < 0 || col >= d)
        throw std::out_of_range("column index out of bounds");
    return data[col];
}

void Vector::set(double val, int col) {
    if (col < 0 || col >= d)
        throw std::out_of_range("col index out of bounds");
    data[col] = val;
}

void Vector::print_vector(int start, int end) const {
    if (start < 0) {
        throw std::out_of_range("lower bound invalid");
    }
    if(end > d){
        throw std::out_of_range("upper bound invalid");
    }

    if (end == -1)
        end = d;

    std::cout<< "[";
    for (int i = start; i < end; i++) {
        std::cout<< data[i] << ",";
    }
    std::cout << "]\n";
}

void Vector::addmul(std::string operation, int col, double num) {
    if (col < 0 || col >= d) {
        throw std::out_of_range("invalid column");
    }
    if (operation == "add") {
          data[col] += num;
      } else if (operation == "mul") {
          data[col] *= num;
    } else {
      throw std::invalid_argument(" operation can only be 'add' or 'mul'");
    }
}
