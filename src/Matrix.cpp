#include "Matrix.h"
#include <iomanip> // For std::setw and std::setprecision

namespace mltoolkit {

// Helper for index calculation
size_t Matrix::getIndex(size_t row, size_t col) const {
    if (row >= rows_ || col >= cols_) {
        throw std::out_of_range("Matrix index out of bounds");
    }
    return row * cols_ + col;
}

// Constructors
Matrix::Matrix(size_t rows, size_t cols)
    : rows_(rows), cols_(cols), data_(rows * cols, 0.0) {
    if (rows == 0 || cols == 0) {
        throw std::invalid_argument("Matrix dimensions must be positive");
    }
}

Matrix::Matrix(size_t rows, size_t cols, double initial_value)
    : rows_(rows), cols_(cols), data_(rows * cols, initial_value) {
    if (rows == 0 || cols == 0) {
        throw std::invalid_argument("Matrix dimensions must be positive");
    }
}

Matrix::Matrix(const std::vector<std::vector<double>>& data) {
    if (data.empty() || data[0].empty()) {
        throw std::invalid_argument("Input data for matrix cannot be empty");
    }
    rows_ = data.size();
    cols_ = data[0].size();
    data_.reserve(rows_ * cols_);
    for (const auto& row_vec : data) {
        if (row_vec.size() != cols_) {
            throw std::invalid_argument("All rows in input data must have the same number of columns");
        }
        data_.insert(data_.end(), row_vec.begin(), row_vec.end());
    }
}

// Basic operations
double& Matrix::operator()(size_t row, size_t col) {
    return data_[getIndex(row, col)];
}

double Matrix::operator()(size_t row, size_t col) const {
    return data_[getIndex(row, col)];
}

// Matrix arithmetic
Matrix Matrix::operator+(const Matrix& other) const {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }
    Matrix result(rows_, cols_);
    for (size_t i = 0; i < data_.size(); ++i) {
        result.data_[i] = data_[i] + other.data_[i];
    }
    return result;
}

Matrix Matrix::operator-(const Matrix& other) const {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw std::invalid_argument("Matrix dimensions must match for subtraction");
    }
    Matrix result(rows_, cols_);
    for (size_t i = 0; i < data_.size(); ++i) {
        result.data_[i] = data_[i] - other.data_[i];
    }
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (cols_ != other.rows_) {
        throw std::invalid_argument("Number of columns in first matrix must equal number of rows in second matrix for multiplication");
    }
    Matrix result(rows_, other.cols_, 0.0);
    for (size_t i = 0; i < rows_; ++i) {
        for (size_t j = 0; j < other.cols_; ++j) {
            for (size_t k = 0; k < cols_; ++k) {
                result(i, j) += (*this)(i, k) * other(k, j);
            }
        }
    }
    return result;
}

Matrix Matrix::operator*(double scalar) const {
    Matrix result(rows_, cols_);
    for (size_t i = 0; i < data_.size(); ++i) {
        result.data_[i] = data_[i] * scalar;
    }
    return result;
}

// Scalar multiplication (scalar * Matrix)
Matrix operator*(double scalar, const Matrix& matrix) {
    return matrix * scalar;
}

// Transpose
Matrix Matrix::transpose() const {
    Matrix result(cols_, rows_);
    for (size_t i = 0; i < rows_; ++i) {
        for (size_t j = 0; j < cols_; ++j) {
            result(j, i) = (*this)(i, j);
        }
    }
    return result;
}

// Print matrix
void Matrix::print() const {
    std::cout << "Matrix (" << rows_ << "x" << cols_ << "):\n";
    for (size_t i = 0; i < rows_; ++i) {
        for (size_t j = 0; j < cols_; ++j) {
            std::cout << std::fixed << std::setprecision(4) << std::setw(10) << (*this)(i, j) << " ";
        }
        std::cout << "\n";
    }
}

} // namespace mltoolkit
