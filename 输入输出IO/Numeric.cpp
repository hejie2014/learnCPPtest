#include <iostream>
#include <limits>

int main()
{
    int age{};

    while (true)
    {
        std::cout << "Enter your age: ";
        std::cin >> age;

        // 如果提取失败
        if (std::cin.fail()) // no extraction took place
        {
            // 清除错误状态
            std::cin.clear(); // reset the state bits back to goodbit so we can use ignore()
            // 清空缓冲区
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear out the bad input from the stream
            continue;                                                           // try again
        }
        // 如果提取成功，但输入不合法
        if (age <= 0) // make sure age is positive
            continue;

        break;
    }

    std::cout << "You entered: " << age << '\n';
}

/*
If the user enters an integer, the extraction will succeed. std::cin.fail() will evaluate to false, skipping the conditional, and (assuming the user entered a positive number), we will hit the break statement, exiting the loop.
如果用户输入的是整数，提取操作就会成功。此时 `std::cin.fail()` 的值为 false，会跳过条件判断，并且（假设用户输入的是正数）程序将执行 break 语句，退出循环。

If the user instead enters input starting with a letter, the extraction will fail. std::cin.fail() will evaluate to true, and we will go into the conditional. At the end of the conditional block, we will hit the continue statement, which will jump back to the top of the while loop, and the user will be asked to enter input again.
如果用户输入的内容以字母开头，提取操作将会失败。此时 `std::cin.fail()` 会返回 `true`，程序将进入条件判断块。在条件块末尾，我们会遇到 `continue` 语句，该语句会跳回 `while` 循环的顶部，并再次要求用户输入。

However, there’s one more case we haven’t tested for, and that’s when the user enters a string that starts with numbers but then contains letters (e.g. “34abcd56”). In this case, the starting numbers (34) will be extracted into age, the remainder of the string (“abcd56”) will be left in the input stream, and the failbit will NOT be set. This causes two potential problems:
然而，还有一种情况我们尚未测试：当用户输入以数字开头但后续包含字母的字符串时（例如 "34abcd56"）。在这种情况下，开头的数字（34）会被提取到 `age` 变量中，而字符串的剩余部分（"abcd56"）会留在输入流中，并且 `failbit` 不会被设置。这会导致两个潜在问题：

If you want this to be valid input, you now have garbage in your stream.
如果你希望这是有效输入，那么流中会残留垃圾数据。
If you don’t want this to be valid input, it is not rejected (and you have garbage in your stream).
如果你不希望这是有效输入，它不会被拒绝（并且流中会残留垃圾数据）。
*/
#include <iostream>
#include <limits>

int main()
{
    int age{};

    while (true)
    {
        std::cout << "Enter your age: ";
        std::cin >> age;

        if (std::cin.fail()) // no extraction took place
        {
            std::cin.clear();                                                   // reset the state bits back to goodbit so we can use ignore()
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear out the bad input from the stream
            continue;                                                           // try again
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear out any additional input from the stream

        if (age <= 0) // make sure age is positive
            continue;

        break;
    }

    std::cout << "You entered: " << age << '\n';
}

/*

如果你不希望这样的输入被视为有效，我们就需要额外做一些处理。幸运的是，之前的解决方案已经完成了一半工作。我们可以使用 `gcount()` 函数来确定被忽略的字符数量。如果输入有效，`gcount()` 应返回 1（即被丢弃的换行符）。如果返回值大于 1，说明用户输入了某些未被正确提取的内容，此时应要求用户重新输入。以下是一个示例：
*/

#include <iostream>
#include <limits>

int main()
{
    int age{};

    while (true)
    {
        std::cout << "Enter your age: ";
        std::cin >> age;

        if (std::cin.fail()) // no extraction took place
        {
            std::cin.clear();                                                   // reset the state bits back to goodbit so we can use ignore()
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear out the bad input from the stream
            continue;                                                           // try again
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear out any additional input from the stream
        if (std::cin.gcount() > 1)                                          // if we cleared out more than one additional character
        {
            continue; // we'll consider this input to be invalid
        }

        if (age <= 0) // make sure age is positive
        {
            continue;
        }

        break;
    }

    std::cout << "You entered: " << age << '\n';
}