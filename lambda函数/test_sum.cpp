/*
We’re going to write a little game with square numbers (numbers which can be created by multiplying an integer with itself (1, 4, 9, 16, 25, …)).
我们来编写一个关于平方数的小游戏（平方数是指一个整数与自身相乘得到的数，如 1、4、9、16、25……）。

To setup the game:  游戏设置如下：

Ask the user to enter a number to start at (e.g. 3).
请用户输入一个起始数字（例如 3）。
Ask the user how many values to generate.
请用户输入要生成的数值个数。
Pick a random integer between 2 and 4. This is the multiplier.
在 2 到 4 之间随机选择一个整数，作为乘数。
Generate the number of values the user indicated. Begining with the starting number, each value should be the next square number, multiplied by the multiplier.
生成用户指定数量的数值。从起始数字开始，每个数值应为下一个平方数乘以该乘数。
To play the game:  为了玩游戏：

The user enters a guess.
用户输入一个猜测。
If the guess matches any generated value, the value is removed from the list and the user gets to guess again.
如果猜测与任何生成的值匹配，该值将从列表中移除，用户可再次进行猜测。
If the user guesses all of the generated values, they win.
如果用户猜中了所有生成的值，他们就获胜。
If the guess does not match a generated value, the user loses and the program tells them the nearest unguessed value.
如果猜测与生成的值不匹配，用户失败，程序会告知他们最接近的未猜中值。
Here are a couple of sample sessions to give you a better understanding of how the game works:
以下是几个示例会话，帮助你更好地理解游戏玩法：

Start where? 4
How many? 5
I generated 5 square numbers. Do you know what each number is after multiplying it by 2?
> 32
Nice! 4 number(s) left.
> 72
Nice! 3 number(s) left.
> 50
Nice! 2 number(s) left.
> 126
126 is wrong! Try 128 next time.
Starting at 4, the program generates the next 5 squares: 16, 25, 36, 49, 64
从 4 开始，课程生成接下来的 5 个平方数：16、25、36、49、64
The program picked 2 as the random multiplier, so each square is multiplied by 2: 32, 50, 72, 98, 128
课程选择了 2 作为随机乘数，因此每个平方数都乘以 2：32、50、72、98、128
Now the user gets to guess.
现在轮到用户猜测了。
32 is in the list.
32 在列表中。
72 is in the list.
72 在列表中。
126 is not in the list, so the user loses. The closest unguessed number is 128.
126 不在列表中，因此用户失败。最接近的未猜中数字是 128。
Start where? 1
How many? 3
I generated 3 square numbers. Do you know what each number is after multiplying it by 4?
> 4
Nice! 2 number(s) left.
> 16
Nice! 1 number(s) left.
> 36
Nice! You found all numbers, good job!
Starting at 1, the program generates the next 3 squares: 1, 4, 9
从 1 开始，程序生成接下来的 3 个平方数：1, 4, 9
The program picked 4 as the random multiplier, so each square is multiplied by 4: 4, 16, 36
课程选择了 4 作为随机乘数，因此每个平方数都乘以 4：4、16、36
The user guesses all numbers correctly and wins the game.
用户正确猜出了所有数字，赢得了游戏。
Tips:  提示：

Use Random.h (8.15 -- Global random numbers (Random.h)) to generate random numbers.
使用 Random.h（8.15 -- 全局随机数 (Random.h)）生成随机数。
Use std::find() (18.3 -- Introduction to standard library algorithms) to search for a number in the list.
使用 std::find() （18.3 -- 标准库算法简介）在列表中搜索数字。
Use std::vector::erase() to remove an element, e.g.
使用 std::vector::erase() 来移除一个元素，例如
auto found{ std::find() };

// Make sure the element was found

myVector.erase(found);
Use std::min_element and a lambda to find the number closest to the user’s guess. std::min_element works analogous to std::max_element from the previous quiz.
使用 std::min_element 和 lambda 来查找最接近用户猜测的数字。 std::min_element 的功能与上一个测验中的 std::max_element 类似。

Hint: Use std::abs from <cmath> to calculate the positive difference between two numbers.
提示：使用 `` 中的 ` std::abs ` 计算两个数的正差。
int distance{ std::abs(3 - 5) }; // 2


*/
#include <algorithm> // std::find, std::min_element
#include <cmath>     // std::abs
#include <cstddef>   // std::size_t
#include <iostream>
#include <vector>
#include "Random.h"

// 使用别名std::vector<int>;
using Numbers = std::vector<int>;

// 游戏配置；生成的平方数的乘数
namespace config
{
    constexpr int multiplierMin{2};
    constexpr int multiplierMax{6};
}

// Generates @count numbers starting at @start*@start and multiplies
// every square number by @multiplier.
// 生成 @count 个数字，从 @start*@start 开始，将每个平方数乘以 @multiplier。
Numbers generateNumbers(int start, int count, int multiplier)
{
    // using Numbers = std::vector<int>;
    // 显示转换int 为 std::size_t
    Numbers numbers(static_cast<std::size_t>(count));

    for (int index = 0; index < count; ++index)
    {
        std::size_t uindex{static_cast<std::size_t>(index)};
        // a * a * multiplier
        numbers[uindex] = (start + index) * (start + index) * multiplier;
    }
    // 返回一个std::vector<int>数组
    return numbers;
}

// Asks the user to input starting number, then generates array of numbers
// 根据用户输入的起始数字，生成数字数组
Numbers setupGame()
{
    // 输入起始数字
    int start{};
    std::cout << "Start where? ";
    std::cin >> start;
    // 输入数字个数
    int count{};
    std::cout << "How many? ";
    std::cin >> count;
    // 随机生成乘数
    int multiplier{Random::get(config::multiplierMin, config::multiplierMax)};

    std::cout << "I generated " << count
              << " square numbers. Do you know what each number is after multiplying it by "
              << multiplier << "?\n";

    return generateNumbers(start, count, multiplier);
}

// Returns the user's guess
// 获取用户猜测的数字
int getUserGuess()
{
    int guess{};

    std::cout << "> ";
    std::cin >> guess;

    return guess;
}

// Searches for the value @guess in @numbers and removes it.
// Returns true if the value was found. False otherwise.
// 在 @numbers 中搜索 @guess 值并删除它。
// 如果值被找到，则返回 true。否则返回 false。
bool findAndRemove(Numbers &numbers, int guess)
{
    // 搜索 用户的猜测；返回 一个迭代器
    auto found{std::find(numbers.begin(), numbers.end(), guess)};
    // 找不到
    if (found == numbers.end())
        return false;
    // 找到了；并删除
    numbers.erase(found);
    return true;
}

// Finds the value in @numbers that is closest to @guess.
// 返回最接近 @guess 的数字。
/*
在 C++（特别是 STL 算法中），几乎所有的自定义比较函数（对于 sort, min_element, max_element, priority_queue 等）都遵循一个黄金法则：
比较函数 comp(a, b) 返回 true 的含义永远是：“按照我的规则，a 应该排在 b 的前面。”
或者更学术一点的说法是：它定义了什么是“严格小于（Strictly Less Than）”。
我们可以把所有的算法都想象成在做排序（从小到大排）：
[ 第1名, 第2名, 第3名, ..., 最后1名 ]
std::sort：把所有元素按你的规则从第 1 名排到最后 1 名。
std::min_element：直接去拿排在第 1 名的元素。
std::max_element：直接去拿排在最后 1 名的元素。
我们用这个黄金法则来套用你的例子：
你的比较函数是：return std::abs(a - guess) < std::abs(b - guess);
这句话的意思是：“距离小的，排在前面”。
如果你对一个数组 [8, 15, 12]，guess = 10 进行排序，计算出的距离分别是 [2, 5, 2]，按照你的规则排好序后，数组变成了：
[8, 12, 15] （距离从小到大：2, 2, 5）
现在：
调用 std::min_element：它去拿第 1 名，拿到了 8（距离最小，最接近）。
调用 std::max_element：它去拿最后 1 名，拿到了 15（距离最大，最远）。
你看，比较函数里的 < 根本没有变，变的是你要拿头部的元素还是尾部的元素！
*/
int findClosestNumber(const Numbers &numbers, int guess)
{
    return *std::min_element(numbers.begin(), numbers.end(),
                             [=](int a, int b)
                             {
                                 return std::abs(a - guess) < std::abs(b - guess);
                             });
    // 找到最接近的数字;a < b 升序 取第一个数字；就是最小值；
}

// Called when the user guesses a number correctly.
// 猜数字正确;并打印相关信息
void printSuccess(const Numbers &numbers)
{
    std::cout << "Nice! ";

    if (numbers.size() == 0)
    {
        std::cout << "You found all numbers, good job!\n";
    }
    else
    {
        std::cout << numbers.size() << " number(s) left.\n";
    }
}

// Called when the user guesses a number that is not in the numbers.
// 猜数字错误;并打印相关信息
void printFailure(const Numbers &numbers, int guess)
{
    // 找到最接近的数字
    int closest{findClosestNumber(numbers, guess)};

    std::cout << guess << " is wrong!\n";

    std::cout << "Try " << closest << " next time.\n";
}

int main()
{
    // 获取数字数组
    Numbers numbers{setupGame()};

    while (true)
    {
        // 获取用户猜测的数字
        int guess{getUserGuess()};
        // findAndRemove(numbers, guess)为假；说明没有猜中；，没有找到
        if (!findAndRemove(numbers, guess))
        {
            printFailure(numbers, guess);
            break;
        }

        printSuccess(numbers);
        // 所有的数字都被猜中；结束循环
        if (numbers.size() == 0)
            break;
    }

    return 0;
}