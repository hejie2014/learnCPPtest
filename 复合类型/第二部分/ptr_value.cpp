#include <iostream>

// [[maybe_unused]] gets rid of compiler warnings about ptr2 being set but not used
void nullify([[maybe_unused]] int *ptr2)
{
    ptr2 = nullptr; // Make the function parameter a null pointer
}
// 需要二级指针来改变原指针
void nullify2([[maybe_unused]] int **ptr2)
{
    *ptr2 = nullptr; // Make the function parameter a null pointer
}
int main()
{
    int x{5};
    int *ptr{&x}; // ptr points to x

    std::cout << "ptr is " << (ptr ? "non-null\n" : "null\n");

    nullify(ptr);

    std::cout << "ptr is " << (ptr ? "non-null\n" : "null\n");
    nullify2(&ptr);

    std::cout << "ptr is " << (ptr ? "non-null\n" : "null\n");
    return 0;
}
/*
ptr is non-null
ptr is non-null
ptr is null
*/