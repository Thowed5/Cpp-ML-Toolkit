#ifndef MATRIX_H
#define MATRIX_H

#include <vector>
#include <iostream>
#include <stdexcept>

namespace mltoolkit {

class Matrix {
public:
    // Constructors
    Matrix(size_t rows, size_t cols);
    Matrix(size_t rows, size_t cols, double initial_value);
    Matrix(const std::vector<std::vector<double>>& data);

    // Basic operations
    size_t getRows() const { return rows_; }
    size_t getCols() const { return cols_; }

    double& operator()(size_t row, size_t col);
    double operator()(size_t row, size_t col) const;

    // Matrix arithmetic
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const; // Matrix multiplication
    Matrix operator*(double scalar) const; // Scalar multiplication

    // Transpose
    Matrix transpose() const;

    // Print matrix
    void print() const;

private:
    size_t rows_;
    size_t cols_;
    std::vector<double> data_;

    // Helper for index calculation
    size_t getIndex(size_t row, size_t col) const;
};

// Scalar multiplication (scalar * Matrix)
Matrix operator*(double scalar, const Matrix& matrix);

} // namespace mltoolkit

#endif // MATRIX_H
