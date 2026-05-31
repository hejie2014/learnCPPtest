// Using a logger  使用日志记录器

#include <plog/Log.h> // Step 1: include the logger headers
#include <plog/Initializers/RollingFileInitializer.h>
#include <iostream>

int getUserInput()
{
    PLOGD << "getUserInput() called"; // PLOGD is defined by the plog library

    std::cout << "Enter a number: ";
    int x{};
    std::cin >> x;
    return x;
}

int main()
{
    plog::init(plog::debug, "Logfile.txt"); // Step 2: initialize the logger

    PLOGD << "main() called"; // Step 3: Output to the log as if you were writing to the console

    int x{getUserInput()};
    std::cout << "You entered: " << x << '\n';

    return 0;
}
/*
Here’s output from the above logger (in the Logfile.txt file):
这里是从上面的日志记录器（在 Logfile.txt 文件中）输出的内容：

2018-12-26 20:03:33.295 DEBUG [4752] [main@19] main() called
2018-12-26 20:03:33.296 DEBUG [4752] [getUserInput@7] getUserInput() called
注意，使用这种方法也不需要条件编译指令，因为大多数日志记录器都有一种减少/消除写入日志输出的方法。这使得代码更容易阅读，因为条件编译行添加了很多杂乱。在 plog 中，可以通过将初始化语句更改为以下内容来暂时禁用日志记录：

plog::init(plog::none , "Logfile.txt"); // plog::none eliminates writing of most messages, essentially turning logging off
对于每个项目，将 somewhere\plog-master\include\ 目录设置为 IDE 中的 include directory 。有关如何在 Visual Studio 中完成此操作的说明请参阅：A.2 -- 使用 Visual Studio 和 Code::Blocks 中的库，以及 A.3 -- 使用 Code::Blocks 中的库。由于 plog 没有预编译的库文件，您可以跳过与预编译库文件相关的部分。

*/