/*
In this quiz, implement the game as follows:
在这个小测验中，请按如下方式实现游戏：

Numbers divisible by only 3 should print “fizz”.
仅能被 3 整除的数字应打印“fizz”。
Numbers divisible by only 5 should print “buzz”.
仅能被 5 整除的数字应打印“buzz”。
Numbers divisible by only 7 should print “pop”.
仅能被 7 整除的数字应打印“pop”。
Numbers divisible by only 11 should print “bang”.
仅能被 11 整除的数字应打印“bang”。
Numbers divisible by only 13 should print “jazz”.
仅能被 13 整除的数字应打印“jazz”。
Numbers divisible by only 17 should print “pow”.
仅能被 17 整除的数字应打印“pow”。
Numbers divisible by only 19 should print “boom”.
仅能被 19 整除的数字应打印“boom”。
Numbers divisible by more than one of the above should print each of the words associated with its divisors.
能被以上多个数字整除的数，应打印其所有除数对应的单词。
Numbers not divisible by any of the above should just print the number.
不能被以上任何数字整除的数，仅打印该数字本身。

*/

// h/t to reader Waldo for suggesting this quiz
#include <cassert>
#include <iostream>
#include <string_view>
#include <vector>

void fizzbuzz(int count)
{
    // We'll make these static so we only have to do initialization once
    // 测试数据不会改变；使用 divisors 和 words 是常量数组，
    static const std::vector divisors{3, 5, 7, 11, 13, 17, 19};
    static const std::vector<std::string_view> words{"fizz", "buzz", "pop", "bang", "jazz", "pow", "boom"};
    // 使用断言判断数量是否一致
    assert(std::size(divisors) == std::size(words) && "fizzbuzz: array sizes don't match");

    // Loop through each number between 1 and count (inclusive)
    // 外层循环判断每一个数子(1 ~ 150);内层循环对每个数字执行6次判断；看是否能被元素整除
    for (int i{1}; i <= count; ++i)
    {
        // 使用printed标志判断；是否需要打印本身
        bool printed{false};

        // Check the current number against each possible divisor
        for (std::size_t j{0}; j < divisors.size(); ++j)
        {
            if (i % divisors[j] == 0)
            { // 整除打印对应的字符串
                std::cout << words[j];
                // 设置标志
                printed = true;
            }
        }
        // 根据标志是否打印
        // If there were no divisors
        if (!printed)
            std::cout << i;

        std::cout << '\n';
    }
}

int main()
{
    fizzbuzz(150);

    return 0;
}