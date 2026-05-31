#include <iostream>

int getValue()
{
    std::cout << "Enter an integer: ";

    int x{};
    std::cin >> x;
    return x;
}

void printCalculation(int x, int y, int z)
{
    std::cout << x + (y * z);
}

int main()
{
    printCalculation(getValue(), getValue(), getValue()); // this line is ambiguous
    // 结果为5,而不是7；Clang 编译器按从左到右的顺序评估参数。GCC 编译器按从右到左的顺序评估参数。
    // 相当于将第一次的 getValue() 的结果赋值给 z ，第二次的 getValue() 的结果赋值给 y ，第三次的 getValue() 的结果赋值给 x 。printCalculation(3,2 , 1)

    return 0;
}
/*
如果您运行这个程序并输入输入值 1 ， 2 和 3 ，您可能会认为这个程序会计算 1 + (2 * 3) 并打印 7 。但这是假设 printCalculation() 的参数会按照从左到右的顺序进行评估（因此参数 x 获得值 1 ， y 获得值 2 ， z 获得值 3 ）。如果相反，参数按照从右到左的顺序进行评估（因此参数 z 获得值 1 ， y 获得值 2 ， x 获得值 3 ），那么程序将打印 5 。
*/

#include <iostream>

int getValue()
{
    std::cout << "Enter an integer: ";

    int x{};
    std::cin >> x;
    return x;
}

void printCalculation(int x, int y, int z)
{
    std::cout << x + (y * z);
}

int main()
{
    int a{getValue()}; // will execute first
    int b{getValue()}; // will execute second
    int c{getValue()}; // will execute third

    printCalculation(a, b, c); // this line is now unambiguous

    return 0;
}
/*
在这个版本中， a 将始终具有值 1 ， b 将具有值 2 ， c 将具有值 3 。当对 printCalculation() 的参数进行评估时，参数评估的顺序无关紧要--参数 x 将始终获得值 1 ， y 将获得值 2 ， z 将获得值 3 。这个版本将确定性地打印 7 。

*/