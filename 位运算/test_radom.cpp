#include <iostream>
#include <random> // for std::mt19937 and std::uniform_int_distribution
                  // 如果你多次运行程序，你会注意到每次都打印出相同的数字！虽然序列中的每个数字相对于前一个数字是随机的，但整个序列根本不是随机的！我们程序的每次运行都会产生完全相同的结果。
                  // 因为我们在初始化 Mersenne Twister 时使用了值初始化，所以每次程序运行时都会使用相同的种子。由于种子相同，生成的随机数也相同。
int main()
{
    std::mt19937 mt{};

    // Create a reusable random number generator that generates uniform numbers between 1 and 6
    std::uniform_int_distribution die6{1, 6}; // for C++14, use std::uniform_int_distribution<> die6{ 1, 6 };

    // Print a bunch of random numbers
    for (int count{1}; count <= 40; ++count)
    {
        std::cout << die6(mt) << '\t'; // generate a roll of the die here

        // If we've printed 10 numbers, start a new row
        if (count % 10 == 0)
            std::cout << '\n';
    }

    return 0;
}
/*
5       1       6       6       1       6       6       2       4       2
1       4       2       2       4       6       6       6       6       6
1       5       6       6       6       1       3       5       5       2
1       1       3       1       6       4       5       6       6       4
*/