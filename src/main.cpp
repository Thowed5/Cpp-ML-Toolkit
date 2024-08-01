#include "Matrix.h"
#include <iostream>

int main() {
    std::cout << "C++ ML Toolkit - Matrix Operations Example\n";

    // Create matrices
    mltoolkit::Matrix A(2, 3, 1.0);
    std::cout << "Matrix A (2x3, all 1.0):\n";
    A.print();

    mltoolkit::Matrix B({
        {1.0, 2.0, 3.0},
        {4.0, 5.0, 6.0}
    });
    std::cout << "\nMatrix B (2x3 from vector):\n";
    B.print();

    // Matrix addition
    try {
        mltoolkit::Matrix C = A + B;
        std::cout << "\nMatrix C = A + B:\n";
        C.print();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }

    // Matrix multiplication
    mltoolkit::Matrix D({
        {7.0, 8.0},
        {9.0, 1.0},
        {2.0, 3.0}
    });
    std::cout << "\nMatrix D (3x2):\n";
    D.print();

    try {
        mltoolkit::Matrix E = B * D;
        std::cout << "\nMatrix E = B * D (2x2):\n";
        E.print();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }

    // Scalar multiplication
    mltoolkit::Matrix F = B * 2.5;
    std::cout << "\nMatrix F = B * 2.5:\n";
    F.print();

    // Transpose
    mltoolkit::Matrix G = B.transpose();
    std::cout << "\nMatrix G = B.transpose() (3x2):\n";
    G.print();

    // Accessing elements
    std::cout << "\nElement B(0, 1): " << B(0, 1) << "\n";
    B(0, 1) = 100.0;
    std::cout << "Updated B(0, 1): " << B(0, 1) << "\n";
    B.print();

    return 0;
}
