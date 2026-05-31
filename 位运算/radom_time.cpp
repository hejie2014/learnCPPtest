#include <iostream>
#include <random> // for std::mt19937
#include <chrono> // for std::chrono

/*
std::chrono::high_resolution_clock 是替代 std::chrono::steady_clock 的一个流行选择。 std::chrono::high_resolution_clock 是使用时间单位最细的时钟，但它可能使用系统时钟来获取当前时间，用户可以更改或回滚它。 std::chrono::steady_clock 可能有更粗粒度的滴答时间，但它是有保证用户无法调整的唯一时钟。
*/
int main()
{
    // Seed our Mersenne Twister using steady_clock
    std::mt19937 mt{static_cast<std::mt19937::result_type>(
        std::chrono::steady_clock::now().time_since_epoch().count())};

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

// 随机库中包含一个名为 std::random_device 的类型，它是一个实现定义的伪随机数生成器（PRNG）。通常我们避免使用实现定义的功能，因为它们没有关于质量或可移植性的保证，但这是一个例外情况。通常 std::random_device 会向操作系统请求一个伪随机数（它如何做到这一点取决于操作系统）。
#include <iostream>
#include <random> // for std::mt19937 and std::random_device

int main()
{
    std::mt19937 mt{std::random_device{}()};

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