#include "vector.h"
#include <iostream>

int main() {
    Vector a(5);
    for (int i = 0; i < 5; i++) {
        a.set(i, i);
    }

    std::cout << a.get(4) << std::endl << a.dimensions() << std::endl;
    a.print_vector();
    std::vector<double> nums = {5, 4, 3, 2, 1, 7};
    Vector b(nums);
    b.print_vector();
    b.print_vector(1, 3);
    b.addmul("mul", 4, 90.3);
    b.print_vector();
    b.addmul("add", 1, 99);
    b.print_vector();
    return 0;
}
