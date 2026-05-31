#include <iostream>

int main()
{
    double zero{0.0};

    double posinf{5.0 / zero}; // positive infinity无穷大
    std::cout << posinf << '\n';

    double neginf{-5.0 / zero}; // negative infinity无穷小
    std::cout << neginf << '\n';

    double z1{0.0 / posinf}; // positive zero 0
    std::cout << z1 << '\n';

    double z2{-0.0 / posinf}; // negative zero -1
    std::cout << z2 << '\n';

    double nan{zero / zero}; // not a number (mathematically invalid) 不是一个数字
    std::cout << nan << '\n';

    return 0;
}
/*
inf
-inf
0
-0
nan
*/