#include <iostream>
int main() {
  double x = 1.0;
  double &r = x;
  double *p = &x;
  r = 2.0;
  *p = *p + 3.0;
  std::cout << x;
  std::cout << r;
  std::cout << *p;
  
  
  return 0;
}
