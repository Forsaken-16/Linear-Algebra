
#include "Matrix.h"
#include "vector.h"
#include <iostream>

int main() {
    Matrix P(2, 2);

    P.set(0, 0, 0.8);
    P.set(0, 1, 0.3);
    P.set(1, 0, 0.2);
    P.set(1, 1, 0.7);

    Vector X(2);
    X.set(1, 0);
    X.set(0, 1);

    int n;
    std::cout << "Enter n: ";
    std::cin >> n;

    // Identity matrix
    Matrix result(2, 2);
    result.set(0, 0, 1);
    result.set(0, 1, 0);
    result.set(1, 0, 0);
    result.set(1, 1, 1);

    // Calculate P^n
    for (int i = 0; i < n; i++)
        result = result.multiply(P);

    std::cout << "\nP^n:";
    result.print();

    // Calculate P^n * X
    Vector Y = vector_transformation(result, X);

    std::cout << "\nP^n * X:\n";
    std::cout << Y.get(0) << "\n";
    std::cout << Y.get(1) << "\n";

    return 0;
}
