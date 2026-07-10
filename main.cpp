#include <iostream>
#include "Matrix.h"
#include "Vector.h"

int main() {

    // --- Vector tests ---
    std::cout << "=== Vector ===\n";
    Vector v(3);
    v.set(1.0, 0);
    v.set(2.0, 1);
    v.set(3.0, 2);
    std::cout << "dimensions: " << v.dimensions() << "\n";
    std::cout << "values: " << v.get(0) << " " << v.get(1) << " " << v.get(2) << "\n";

    try {
        v.get(5);
    } catch (const std::out_of_range& e) {
        std::cout << "caught exception: " << e.what() << "\n";
    }

    // --- Matrix construction and print ---
    std::cout << "\n=== Matrix basic ===\n";
    Matrix A(2, 3);
    A.set(0, 0, 1); A.set(0, 1, 2); A.set(0, 2, 3);
    A.set(1, 0, 4); A.set(1, 1, 5); A.set(1, 2, 6);
    std::cout << "A:";
    A.print();

    // --- get ---
    std::cout << "A[1][2] = " << A.get(1, 2) << "\n";

    // --- bounds check on get ---
    try {
        A.get(10, 0);
    } catch (const std::out_of_range& e) {
        std::cout << "caught exception: " << e.what() << "\n";
    }

    // --- swap_rows ---
    std::cout << "\n=== swap_rows ===\n";
    Matrix B(3, 3);
    B.set(0,0,1); B.set(0,1,2); B.set(0,2,3);
    B.set(1,0,4); B.set(1,1,5); B.set(1,2,6);
    B.set(2,0,7); B.set(2,1,8); B.set(2,2,9);
    std::cout << "before:"; B.print();
    B.swap_rows(0, 2);
    std::cout << "after swapping rows 0 and 2:"; B.print();

    // --- multiply_row ---
    std::cout << "\n=== multiply_row ===\n";
    B.multiply_row(0, 2.0);
    std::cout << "row 0 multiplied by 2:"; B.print();

    // --- multiply_col ---
    std::cout << "\n=== multiply_col ===\n";
    B.multiply_col(1, 3.0);
    std::cout << "col 1 multiplied by 3:"; B.print();

    // --- add_rows ---
    std::cout << "\n=== add_rows ===\n";
    Matrix C(3, 3);
    C.set(0,0,1); C.set(0,1,2); C.set(0,2,3);
    C.set(1,0,4); C.set(1,1,5); C.set(1,2,6);
    C.set(2,0,7); C.set(2,1,8); C.set(2,2,9);
    std::cout << "before:"; C.print();
    C.add_rows(2, 0, -1.0);
    std::cout << "row 2 += -1 * row 0:"; C.print();

    // --- REF ---
    std::cout << "\n=== REF ===\n";
    Matrix D(3, 3);
    D.set(0,0,2); D.set(0,1,1); D.set(0,2,-1);
    D.set(1,0,-3); D.set(1,1,-1); D.set(1,2,2);
    D.set(2,0,-2); D.set(2,1,1); D.set(2,2,2);
    std::cout << "before:"; D.print();
    int ref_rank = D.REF();
    std::cout << "after REF:"; D.print();
    std::cout << "rank = " << ref_rank << "\n";

    // --- RREF ---
    std::cout << "\n=== RREF ===\n";
    Matrix E(3, 3);
    E.set(0,0,2); E.set(0,1,1); E.set(0,2,-1);
    E.set(1,0,-3); E.set(1,1,-1); E.set(1,2,2);
    E.set(2,0,-2); E.set(2,1,1); E.set(2,2,2);
    std::cout << "before:"; E.print();
    int rref_rank = E.RREF();
    std::cout << "after RREF:"; E.print();
    std::cout << "rank = " << rref_rank << "\n";

    // --- multiply ---
    std::cout << "\n=== Matrix multiply ===\n";
    Matrix F(2, 3);
    F.set(0,0,1); F.set(0,1,2); F.set(0,2,3);
    F.set(1,0,4); F.set(1,1,5); F.set(1,2,6);

    Matrix G(3, 2);
    G.set(0,0,7);  G.set(0,1,8);
    G.set(1,0,9);  G.set(1,1,10);
    G.set(2,0,11); G.set(2,1,12);

    std::cout << "F:"; F.print();
    std::cout << "G:"; G.print();
    Matrix H = F.multiply(G);
    std::cout << "F * G:"; H.print();
    // expected: [58 64 ; 139 154]

    // --- multiply dimension mismatch ---
    try {
        F.multiply(F);
    } catch (const std::invalid_argument& e) {
        std::cout << "caught exception: " << e.what() << "\n";
    }

    // --- vector_transformation ---
    std::cout << "\n=== vector_transformation ===\n";
    Matrix T(2, 3);
    T.set(0,0,1); T.set(0,1,0); T.set(0,2,0);
    T.set(1,0,0); T.set(1,1,1); T.set(1,2,0);

    Vector u(3);
    u.set(5.0, 0);
    u.set(7.0, 1);
    u.set(9.0, 2);

    Vector result = vector_transformation(T, u);
    std::cout << "T * u = " << result.get(0) << " " << result.get(1) << "\n";
    // expected: 5 7  (identity-like transformation drops the third component)

    // --- vector_transformation dimension mismatch ---
    try {
        Vector bad(5);
        vector_transformation(T, bad);
    } catch (const std::invalid_argument& e) {
        std::cout << "caught exception: " << e.what() << "\n";
    }

    return 0;
}
