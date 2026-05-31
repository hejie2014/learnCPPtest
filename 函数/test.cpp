#include <iostream>

int factorial(int n)
{
    if (n <= 0)
        return 1;

    return factorial(n - 1) * n;
}
// n! = n* (n -1)!
int main()
{
    for (int count{0}; count < 7; ++count)
        std::cout << factorial(count) << '\n';
}

// 编写一个递归函数，接收一个整数作为输入，返回该整数中每个单独数字的和（例如 357 = 3 + 5 + 7 = 15）。输出输入值 93427 的答案（结果为 25）。假设输入值为正数。
#include <iostream>

int sumDigits(int x)
{
    if (x < 10)
        return x;
    /*
    1. fun(357) ==> fun(35) + 7==> fun(3) + 5 + 7 ==> 3 + 5 + 7

    */
    return sumDigits(x / 10) + x % 10;
}

int main()
{
    std::cout << sumDigits(93427);
}

// 使用方法 1 时，我们需要按相反顺序打印二进制位。这意味着你的打印语句应该放在递归调用之后。
#include <iostream>

// h/t to reader Gapo for this solution
void printBinary(int x)
{
    // Termination case
    if (x == 0)
        return;

    // Recurse to the next bit
    // 求解二进制；不断除2；取余数
    printBinary(x / 2);

    // Print out the remainders (in reverse order)
    // 输出二进制位;也就是余数
    std::cout << x % 2;
}

int main()
{
    int x;
    std::cout << "Enter a positive integer: ";
    std::cin >> x;

    printBinary(x);
}