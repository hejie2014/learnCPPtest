#include <iostream>
#include <limits>
#include <cstdlib>
// 错误情况 2：提取成功但存在多余输入
void ignoreLine()
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
// returns true if std::cin has unextracted input on the current line, false otherwise
bool hasUnextractedInput()
{
    return !std::cin.eof() && std::cin.peek() != '\n';
}

double getDouble()
{
    while (true) // Loop until user enters a valid input
    {
        std::cout << "Enter a decimal number: ";
        double x{};
        std::cin >> x;

        // NOTE: YOU SHOULD CHECK FOR A FAILED EXTRACTION HERE (see section below)

        // If there is extraneous input, treat as failure case
        if (hasUnextractedInput())
        {
            ignoreLine(); // remove extraneous input
            continue;
        }

        return x;
    }
}
// 错误情况 3：提取失败
if (std::cin.fail()) // If the previous extraction failed
{
    // Let's handle the failure
    std::cin.clear(); // Put us back in 'normal' operation mode
    ignoreLine();     // And remove the bad input
}
if (!std::cin) // If the previous extraction failed
{
    // Let's handle the failure
    std::cin.clear(); // Put us back in 'normal' operation mode
    ignoreLine();     // And remove the bad input
}
// 错误情况 3：提取失败
bool clearFailedExtraction()
{
    // 在 C++ 中，EOF 是一种错误状态，而不是一个字符。不同的操作系统有特殊的字符组合，这些组合被视为“用户输入的 EOF 请求”。这些有时被称为“EOF 字符”。
    // 尽管 std::cin.clear() 会清除 EOF 错误，但如果输入流已断开，下一次输入请求将再次产生 EOF 错误。当我们的输入位于 while(true) 循环内部时，这就会引发问题，因为我们将陷入 EOF 错误的无限循环中。
    // 由于键盘输入的 EOF 字符旨在终止输入流，最佳做法是通过 std::cin.eof() 检测到 EOF 后终止程序。
    if (!std::cin)
    {
        if (std::cin.eof())
        {
            std::exit(0);
        }
        // Let's handle the failure
        std::cin.clear(); // Put us back in 'normal' operation mode
        ignoreLine();     // And remove the bad input

        return true;
    }
    return false;
}
// 错误情况 4：提取成功但用户输入导致数值溢出
void test()
{
    std::int16_t x{}; // x is 16 bits, holds from -32768 to 32767
    std::cout << "Enter a number between -32768 and 32767: ";
    std::cin >> x;

    std::int16_t y{}; // y is 16 bits, holds from -32768 to 32767
    std::cout << "Enter another number between -32768 and 32767: ";
    std::cin >> y;

    std::cout << "The sum is: " << x + y << '\n';
    // 在上述情况中， std::cin 会立即进入“失败模式”，同时将最接近范围内的值赋给变量。当输入值大于该类型允许的最大值时，最接近范围内的值就是该类型的最大值。因此， x 最终被赋值为 32767 。后续输入会被跳过，导致 y 保持初始值 0 。我们可以采用与提取失败相同的方式处理此类错误。
    //  恢复cin的正常状态； 清空缓冲区；
}