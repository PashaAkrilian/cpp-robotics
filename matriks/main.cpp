#include <iostream>
#include "matrix.hpp"

int main (){
    Matrix a(2, 3, 1.0);
    a(0, 1) = 5.0;
    std::cout << "a (" << a.rows() << "x" << a.cols() << "):\n" << a << "\n\n";

    Matrix b(2, 3, 2.0);
    std::cout << "a + b:\n" << (a + b) << "\n\n";
    std::cout << "a - b:\n" << (a - b) << "\n\n";

    Matrix c(3, 2, 1.0);
    std::cout << "a * c:\n" << (a * c) << "\n\n";
    std::cout << "2 * a:\n" << (2.0 * a) << "\n";

    return 0;
}