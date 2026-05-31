#include <iostream>
#include <cstddef> // for NULL

void print(int x) // this function accepts an integer
{
    std::cout << "print(int): " << x << '\n';
}

void print(int *ptr) // this function accepts an integer pointer
{
    std::cout << "print(int*): " << (ptr ? "non-null\n" : "null\n");
}

int main()
{
    int x{5};
    int *ptr{&x};

    print(ptr); // always calls print(int*) because ptr has type int* (good)
    print(0);   // always calls print(int) because 0 is an integer literal (hopefully this is what we expected)

    print(NULL); // this statement could do any of the following:
    // call print(int) (Visual Studio does this)
    // call print(int*)
    // result in an ambiguous function call compilation error (gcc and Clang do this)

    print(nullptr); // always calls print(int*)

    return 0;
}