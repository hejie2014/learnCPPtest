#include <cstdlib> // for std::exit
#include <iostream>
#include <limits> // for std::numeric_limits
// 清空缓冲区
void ignoreLine()
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// returns true if extraction failed, false otherwise
// 处理提取失败的情况
bool clearFailedExtraction()
{
    // Check for failed extraction
    if (!std::cin) // If the previous extraction failed
    {
        // 判断是否是EOF错误
        if (std::cin.eof()) // If the stream was closed
        {
            std::exit(0); // Shut down the program now
        }

        // Let's handle the failure
        // //  恢复cin的正常状态； 清空缓冲区；
        std::cin.clear(); // Put us back in 'normal' operation mode
        ignoreLine();     // And remove the bad input

        return true;
    }

    return false;
}

double getDouble()
{
    while (true) // Loop until user enters a valid input
    {
        std::cout << "Enter a decimal number: ";
        double x{};
        std::cin >> x;
        // 如果提取失败，clearFailedExtraction() 会处理错误并返回 true，我们在这种情况下会显示错误消息并继续循环以重新尝试输入。
        if (clearFailedExtraction())
        {
            std::cout << "Oops, that input is invalid.  Please try again.\n";
            continue;
        }

        ignoreLine(); // Remove any extraneous input
        return x;     // Return the value we extracted
    }
}

char getOperator()
{
    while (true) // Loop until user enters a valid input
    {
        std::cout << "Enter one of the following: +, -, *, or /: ";
        char operation{};
        std::cin >> operation;
        // 如果提取成功；则清空缓冲区；
        if (!clearFailedExtraction()) // we'll handle error messaging if extraction failed below
            ignoreLine();             // remove any extraneous input (only if extraction succeded)

        // Check whether the user entered meaningful input
        // 检查操作符是否有效；有效则返回；以及处理提取失败的情况，进入default
        /*
        operation 没有被成功赋值，它仍然是初始化的 '\0'（空字符）。
        程序继续执行 switch(operation)。'\0' 肯定不匹配 +、-、*、/，所以落入 default，打印 "Oops..."。
        default 执行完后，循环自然回到开头，要求用户重新输入。
        这其实是用 default 统一处理了两种“无效输入”：
            1.提取失败（operation 为 '\0'）
            2.提取成功但字符不是运算符（例如用户输入了 %）
        */
        switch (operation)
        {
        case '+':
        case '-':
        case '*':
        case '/':
            return operation; // Return the entered char to the caller
        default:              // Otherwise tell the user what went wrong
            std::cout << "Oops, that input is invalid.  Please try again.\n";
        }
    }
}

void printResult(double x, char operation, double y)
{
    std::cout << x << ' ' << operation << ' ' << y << " is ";

    switch (operation)
    {
    case '+':
        std::cout << x + y << '\n';
        return;
    case '-':
        std::cout << x - y << '\n';
        return;
    case '*':
        std::cout << x * y << '\n';
        return;
    case '/':
        if (y == 0.0)
            break;

        std::cout << x / y << '\n';
        return;
    }

    std::cout << "???"; // Being robust means handling unexpected parameters as well, even though getOperator() guarantees operation is valid in this particular program
}

int main()
{
    double x{getDouble()};
    char operation{getOperator()};
    double y{getDouble()};

    // Handle division by 0
    // 进行除法操作时，除数不能为0
    while (operation == '/' && y == 0.0)
    {
        std::cout << "The denominator cannot be zero.  Try again.\n";
        y = getDouble();
    }

    printResult(x, operation, y);

    return 0;
}

/*
又在等待整行结束。
EOF 并不会自动结束当前已经开始的控制台输入行。
/: q^Z
d
Oops, that input is invalid.  Please try again.
第一次 Enter 后：
    operation = 'q'
    std::cin.good() == true
第二次 Enter 后：
    卡主是ignoreLine()等待换行符'\n'
    ignoreLine() 完成

然后：
default:
    "Oops..."
所以会出现：
q^Z
d
Oops...
看起来像：
“按两次回车才继续”。
*/