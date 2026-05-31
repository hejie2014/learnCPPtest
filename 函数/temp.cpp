#include <iostream>
#include <cstdarg> // needed to use ellipsis

// The ellipsis must be the last parameter
/*
方法二：使用哨兵值。哨兵是一种特殊值，当循环遇到它时就会终止。例如在字符串中，空终止符被用作哨兵值来表示字符串的结尾。对于省略号参数，哨兵通常作为最后一个参数传入。下面是使用哨兵值-1 重写的 findAverage()示例：
*/
double findAverage(int first, ...)
{
    // We have to deal with the first number specially
    int sum{first};

    // We access the ellipsis through a va_list, so let's declare one
    std::va_list list;

    // We initialize the va_list using va_start.  The first argument is
    // the list to initialize.  The second argument is the last non-ellipsis
    // parameter.
    va_start(list, first);

    int count{1};
    // Loop indefinitely
    while (true)
    {
        // We use va_arg to get values out of our ellipsis
        // The first argument is the va_list we're using
        // The second argument is the type of the value
        int arg{va_arg(list, int)};

        // If this parameter is our sentinel value, stop looping
        if (arg == -1)
            break;

        sum += arg;
        ++count;
    }

    // Cleanup the va_list when we're done.
    va_end(list);

    return static_cast<double>(sum) / count;
}

int main()
{
    std::cout << findAverage(1, 2, 3, 4, 5, -1) << '\n';
    std::cout << findAverage(1, 2, 3, 4, 5, 6, -1) << '\n';

    return 0;
}

/*
在这个例子中，我们传入一个字符串，该字符串编码了可选变量的数量及其类型。巧妙之处在于，这让我们能够处理不同类型的参数。然而，这种方法也有缺点：解码字符串可能有些晦涩难懂，而且如果可选参数的数量或类型与解码字符串不完全匹配，就可能会出现问题。
For those of you coming from C, this is what printf does!
对于从 C 语言过来的各位，这就是 printf 所做的事情！
*/

#include <iostream>
#include <string_view>
#include <cstdarg> // needed to use ellipsis

// The ellipsis must be the last parameter
double findAverage(std::string_view decoder, ...)
{
    double sum{0};

    // We access the ellipsis through a va_list, so let's declare one
    std::va_list list;

    // We initialize the va_list using va_start.  The first argument is
    // the list to initialize.  The second argument is the last non-ellipsis
    // parameter.
    va_start(list, decoder);

    for (auto codetype : decoder)
    {
        switch (codetype)
        {
        case 'i':
            sum += va_arg(list, int);
            break;

        case 'd':
            sum += va_arg(list, double);
            break;
        }
    }

    // Cleanup the va_list when we're done.
    va_end(list);

    return sum / std::size(decoder);
}

int main()
{
    std::cout << findAverage("iiiii", 1, 2, 3, 4, 5) << '\n';
    std::cout << findAverage("iiiiii", 1, 2, 3, 4, 5, 6) << '\n';
    std::cout << findAverage("iiddi", 1, 2, 3.5, 4.5, 5) << '\n';

    return 0;
}