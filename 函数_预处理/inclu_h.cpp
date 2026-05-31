#include <iostream>

void doSomething(); // forward declaration for function doSomething()

void doSomething();

int main()
{
    doSomething();

    return 0;
}
void doSomething()
{
    std::cout << "Hello, World!" << std::endl;
}