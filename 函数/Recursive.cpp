#include <iostream>

// 当前函数的结束；依赖下一个函数的返回
void countDown(int count)
{
    std::cout << "push " << count << '\n';

    if (count > 1) // termination condition
        countDown(count - 1);

    std::cout << "pop " << count << '\n';
}

int main()
{
    countDown(5);
    return 0;
}
/*
push 5
push 4
push 3
push 2
push 1
countDown(1)
countDown(2)
countDown(3)
countDown(4)
countDown(5)
main()
push 5
push 4
push 3
push 2
push 1
pop 1
pop 2
pop 3
pop 4
pop 5
*/

#include <iostream>

int fibonacci(int count)
{
    if (count == 0)
        return 0; // base case (termination condition)
    if (count == 1)
        return 1; // base case (termination condition)
    return fibonacci(count - 1) + fibonacci(count - 2);
}

// And a main program to display the first 13 Fibonacci numbers
int main()
{
    for (int count{0}; count < 13; ++count)
        std::cout << fibonacci(count) << ' ';

    return 0;
}