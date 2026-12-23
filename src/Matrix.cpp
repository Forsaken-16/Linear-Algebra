#include "Matrix.h"
#include "vector.h"
#include <iostream>
#include <cmath>

Matrix::Matrix(int rows, int columns)
    : r(rows), c(columns), data(r, std::vector<double>(c))
{}

void Matrix::input() {
    std::cout << "Enter matrix elements:" << std::endl;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            std::cout << "element[" << i << "][" << j << "]: ";
            std::cin >> data[i][j];
        }
}

void Matrix::print() const {
    std::cout << "\nMatrix:\n";
    for (int i = 0; i < r; i++) {
        std::cout << "[";
        for (int j = 0; j < c; j++)
            std::cout << data[i][j] << " ";
        std::cout << "]" << std::endl;
    }
}

int Matrix::rows() const { return r; }
int Matrix::columns() const { return c; }

void Matrix::set(int row, int col, double value) {
    if (row < 0 || row >= r || col < 0 || col >= c)
        throw std::out_of_range("index out of bounds");
    data[row][col] = value;
}

double Matrix::get(int row, int col) const {
    if (row < 0 || row >= r || col < 0 || col >= c)
        throw std::out_of_range("index out of bounds");
    return data[row][col];
}

void Matrix::swap_rows(int r1, int r2) {
    std::swap(data[r1], data[r2]);
}

void Matrix::multiply_row(int row, double scalar) {
    if (row < 0 || row >= r)
        throw std::out_of_range("row index out of bounds");
    for (int i = 0; i < c; i++)
        data[row][i] = scalar * data[row][i];
}

void Matrix::multiply_col(int col, double scalar) {
    if (col < 0 || col >= c)
        throw std::out_of_range("column index out of bounds");
    for (int i = 0; i < r; i++)
        data[i][col] = scalar * data[i][col];
}

void Matrix::add_rows(int target, int source, double scalar) {
    for (int i = 0; i < c; i++)
        data[target][i] += scalar * data[source][i];
}

void Matrix::eliminate_below(int pivot_row, int pivot_col) {
    for (int i = pivot_row + 1; i < r; i++)
        add_rows(i, pivot_row, -data[i][pivot_col] / data[pivot_row][pivot_col]);
}

void Matrix::eliminate_above(int pivot_row, int pivot_col) {
    for (int i = pivot_row - 1; i >= 0; i--)
        add_rows(i, pivot_row, -data[i][pivot_col] / data[pivot_row][pivot_col]);
}

int Matrix::find_pivot_row(int start_row, int col) {
    for (int i = start_row; i < r; i++)
        if (std::abs(data[i][col]) > 1e-9) return i;
    return -1;
}

int Matrix::find_pivot_col(int row, int start_col) {
    for (int i = start_col; i < c; i++)
        if (std::abs(data[row][i]) > 1e-9) return i;
    return -1;
}

int Matrix::REF() {
    int pivot_col = 0, pivot_row = 0, rank = 0;
    while (pivot_row < r && pivot_col < c) {
        int found_row = find_pivot_row(pivot_row, pivot_col);
        if (found_row == -1) { pivot_col++; continue; }
        rank++;
        if (found_row != pivot_row) swap_rows(pivot_row, found_row);
        eliminate_below(pivot_row, pivot_col);
        pivot_row++;
        pivot_col++;
    }
    return rank;
}

int Matrix::RREF() {
    int pivot_row = 0, pivot_col = 0, rank = 0;
    while (pivot_row < r && pivot_col < c) {
        int found_row = find_pivot_row(pivot_row, pivot_col);
        if (found_row == -1) { pivot_col++; continue; }
        rank++;
        if (found_row != pivot_row) swap_rows(pivot_row, found_row);
        multiply_row(pivot_row, 1.0 / data[pivot_row][pivot_col]);
        eliminate_below(pivot_row, pivot_col);
        pivot_row++;
        pivot_col++;
    }
    for (int i = rank - 1; i >= 0; i--) {
        int pivot = find_pivot_col(i, 0);
        if (pivot != -1) eliminate_above(i, pivot);
    }
    return rank;
}

Matrix Matrix::multiply(const Matrix& other) const {
    if (c != other.r)
        throw std::invalid_argument("incompatible dimensions for multiply");
    Matrix result(r, other.c);
    for (int i = 0; i < r; i++)
        for (int j = 0; j < other.c; j++) {
            double dot_product = 0.0;
            for (int k = 0; k < c; k++)
                dot_product += get(i, k) * other.get(k, j);
            result.set(i, j, dot_product);
        }
    return result;
}

Vector vector_transformation(const Matrix& A, const Vector& x) {
    if (A.columns() != x.dimensions())
        throw std::invalid_argument("incompatible dimensions for transformation");
    Vector B(A.rows());
    for (int i = 0; i < A.rows(); i++) {
        double dot_product = 0.0;
        for (int j = 0; j < A.columns(); j++)
            dot_product += A.get(i, j) * x.get(j);
        B.set(dot_product, i);
    }
    return B;
}
