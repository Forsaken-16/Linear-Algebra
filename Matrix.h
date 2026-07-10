#ifndef MATRIX_H
#define MATRIX_H

#include <vector>
#include <stdexcept>
#include "Vector.h"

class Matrix {
    int r;
    int c;
    std::vector<std::vector<double>> data;

    void eliminate_below(int pivot_row, int pivot_col);
    void eliminate_above(int pivot_row, int pivot_col);
    int find_pivot_row(int start_row, int col);
    int find_pivot_col(int row, int start_col);

public:
    Matrix(int rows, int columns);
    void input();
    void print() const;
    int rows() const;
    int columns() const;
    void set(int row, int col, double value);
    double get(int row, int col) const;
    void swap_rows(int r1, int r2);
    void multiply_row(int row, double scalar);
    void multiply_col(int col, double scalar);
    void add_rows(int target, int source, double scalar);
    int REF();
    int RREF();
    Matrix multiply(const Matrix& other) const;
};

Vector vector_transformation(const Matrix& A, const Vector& x);

#endif
