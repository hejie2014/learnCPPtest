#include <algorithm> // std::find, std::min_element
#include <cmath>     // std::abs
#include <cstddef>   // std::size_t
#include <iostream>
#include <vector>
#include "Random.h" // 自定义随机数生成器

// 类型别名，使代码更具可读性：Numbers 表示整数动态数组
using Numbers = std::vector<int>;

// 游戏配置常量，统一管理数值范围
namespace config
{
    constexpr int multiplierMin{2}; // 乘数的最小可能值（含）
    constexpr int multiplierMax{6}; // 乘数的最大可能值（含）
}

/**
 * 生成游戏用数字序列
 *
 * @param start      起始数字（其平方将作为序列的基数）
 * @param count      要生成的数字个数
 * @param multiplier 乘数，每个平方数将乘以该值
 * @return          包含 count 个整数的 Numbers 容器
 *
 * 规则：第 i 个数 = (start + i)² * multiplier
 * 例如 start=2, count=3, multiplier=3 → [12, 27, 48]  因为 (2²*3=12, 3²*3=27, 4²*3=48)
 */
Numbers generateNumbers(int start, int count, int multiplier)
{
    // 预分配空间，避免后续插入时的重新分配
    Numbers numbers(static_cast<std::size_t>(count));

    for (int index = 0; index < count; ++index)
    {
        std::size_t uindex{static_cast<std::size_t>(index)}; // 转换为无符号索引（避免警告）
        numbers[uindex] = (start + index) * (start + index) * multiplier;
    }

    return numbers;
}

/**
 * 游戏初始化：获取用户输入，生成数字序列
 *
 * 向用户询问起始数字和数量，随机生成乘数，
 * 然后调用 generateNumbers 产生答案序列。
 *
 * @return 生成的 Numbers 容器（答案列表）
 */
Numbers setupGame()
{
    int start{};
    std::cout << "Start where? ";
    std::cin >> start;

    int count{};
    std::cout << "How many? ";
    std::cin >> count;

    // 在 [multiplierMin, multiplierMax] 范围内取随机乘数
    int multiplier{Random::get(config::multiplierMin, config::multiplierMax)};

    // 提示用户游戏开始
    std::cout << "I generated " << count
              << " square numbers. Do you know what each number is after multiplying it by "
              << multiplier << "?\n";

    return generateNumbers(start, count, multiplier);
}

/**
 * 获取用户的猜测值
 *
 * @return 用户输入的整数
 */
int getUserGuess()
{
    int guess{};

    std::cout << "> ";
    std::cin >> guess;

    return guess;
}

/**
 * 在数字列表中查找并移除指定的猜测值
 *
 * @param numbers 当前的数字列表（将被修改）
 * @param guess   用户猜测的值
 * @return       如果找到并移除返回 true，否则返回 false
 */
bool findAndRemove(Numbers &numbers, int guess)
{
    // 使用 std::find 进行线性搜索
    auto found{std::find(numbers.begin(), numbers.end(), guess)};

    if (found == numbers.end()) // 未找到
        return false;

    // 找到后删除该元素（容器大小减 1）
    numbers.erase(found);
    return true;
}

/**
 * 在数字列表中查找最接近 guess 的值
 *
 * @param numbers 当前的数字列表（只读）
 * @param guess   用户猜测的值
 * @return        列表中与 guess 绝对差值最小的数
 *
 * 使用 std::min_element 和 lambda 表达式，根据到 guess 的距离确定最小值
 */
int findClosestNumber(const Numbers &numbers, int guess)
{
    return *std::min_element(numbers.begin(), numbers.end(),
                             // 比较函数：a 比 b 更“小”当 a 离 guess 更近
                             [=](int a, int b)
                             {
                                 // 利用 < 确保严格的弱排序，等距时保留第一个元素
                                 return std::abs(a - guess) < std::abs(b - guess);
                             });
}

/**
 * 用户猜中时的输出处理
 *
 * @param numbers 当前剩余的数字列表（只读）
 */
void printSuccess(const Numbers &numbers)
{
    std::cout << "Nice! ";

    if (numbers.size() == 0)
    {
        // 所有数字均已猜出，游戏胜利
        std::cout << "You found all numbers, good job!\n";
    }
    else
    {
        // 提示剩余数字个数
        std::cout << numbers.size() << " number(s) left.\n";
    }
}

/**
 * 用户猜错时的输出处理
 *
 * @param numbers 当前剩余的数字列表（只读）
 * @param guess   用户猜测的错误值
 *
 * 输出猜测值，并给出最接近的正确数字作为提示
 */
void printFailure(const Numbers &numbers, int guess)
{
    int closest{findClosestNumber(numbers, guess)};

    std::cout << guess << " is wrong!\n";
    std::cout << "Try " << closest << " next time.\n";
}

/**
 * 主游戏循环
 *
 * 整体流程：
 * 1. 初始化游戏，生成数字序列
 * 2. 循环接收用户输入：
 *    - 若猜中，从列表中移除该数，检查是否全部猜完
 *    - 若猜错，输出失败信息并结束游戏
 */
int main()
{
    // 设置游戏，获得初始数字列表
    Numbers numbers{setupGame()};

    while (true)
    {
        int guess{getUserGuess()};

        if (!findAndRemove(numbers, guess))
        {
            // 猜错：提示并退出循环
            printFailure(numbers, guess);
            break;
        }

        // 猜对：输出成功信息
        printSuccess(numbers);
        if (numbers.size() == 0) // 全部猜完，退出循环
            break;
    }

    return 0;
}