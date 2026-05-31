#include <iostream>

int main()
{
    char number{140};
    std::cout << number << '\n';

    char number{130};
    std::cout << number << '\n';
    // assume 4 byte integers
    int x{2'147'483'647}; // the maximum value of a 4-byte signed integer
    std::cout << x << '\n';

    x = x + 1; // integer overflow, undefined behavior
    std::cout << x << '\n';

    return 0;
}