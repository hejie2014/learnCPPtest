#include <iostream>
#include <limits>
#include <cstdlib>

// 错误情况 2：提取成功但存在多余输入
void ignoreLine()
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
// 当用户输入了多余内容时会要求其重新输入
bool hasUnextractedInput()
{
    return !std::cin.eof() && std::cin.peek() != '\n';
}
double getDouble()
{
    while (true)
    {
        std::cout << "Enter a double value: ";
        double d{};
        std::cin >> d;
        if (hasUnextractedInput())
        {
            ignoreLine();
            continue;
        }
        return d;
    }
}
/*
std::cin.eof() 函数会在最后一次输入操作（此处为提取到 x 的操作）到达输入流末尾时返回 true 。
std::cin.peek() 函数允许我们查看输入流中的下一个字符，而无需将其提取出来。
首先，我们调用 std::cin.eof() 来检查提取到 x 的操作是否到达了输入流的末尾。如果是，则说明所有字符都已被提取，这是一个成功的情况
否则， std::cin 中必定还有待提取的额外字符。此时，我们调用 std::cin.peek() 来预读下一个待提取字符（但不实际提取）。若该字符为 '\n' ，则说明已将该行输入的所有字符全部提取至 x ，这也属于成功情况。
然而，如果下一个字符不是 '\n' ，则说明用户输入了未被提取到 x 的多余内容。这就是我们的失败情况。我们需要清除所有多余输入，然后 continue 回到循环顶部重新尝试。
如果你在理解 hasUnextractedInput() 中的布尔表达式时遇到困难，这并不奇怪——包含否定运算的布尔表达式确实难以理解。在这种情况下，使用德摩根定律会有所帮助。一个等价的表达式是 return !(std::cin.eof() || std::cin.peek() == '\n'); 。这更清晰地表明我们正在检测 EOF 或换行符。如果其中任何一个为真，说明我们已经提取了所有输入。然后我们应用 operator! 来判断是否尚未提取所有输入，即仍有未提取的输入。
*/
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
}

// 错误情况 1：提取成功但输入无意义
char getOperation()
{

    while (true)
    {
        std::cout << "Enter an operation(+,-,*,/): ";
        char op{};
        std::cin >> op;
        // 直到返回一个有效的操作符才返回，否则继续循环；
        switch (op)
        {
        case '+':
        case '-':
        case '*':
        case '/':
            return op; // return it to the caller
        default:       // otherwise tell the user what went wrong
            std::cout << "Oops, that input is invalid.  Please try again.\n";
        }
    }
}

void printResult(double x, char operation, double y)
{
    std::cout << x << " " << operation << " " << y << " = ";
    switch (operation)
    {
    case '+':
        std::cout << x + y;
        break;
    case '-':
        std::cout << x - y;
        break;
    case '*':
        std::cout << x * y;
        break;
    case '/':
        std::cout << x / y;
        break;
    }
}

int main()
{
    double x{getDouble()};
    char operation{getOperation()};
    double y{getDouble()};
    printResult(x, operation, y);
    return 0;
}