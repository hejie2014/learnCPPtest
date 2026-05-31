#include <iostream>
#include <cstdarg> // 引入C标准参数库，用于处理可变参数（ellipsis "..."）

/**
 * 计算可变数量整数的平均值
 *
 * @param count 可变参数的数量（不包括count本身）
 * @param ...   可变参数列表（ellipsis），必须是函数的最后一个参数
 * @return      所有可变参数的平均值（double类型）
 *
 * 注意事项：
 * - 可变参数没有类型安全检查
 * - 调用者必须确保传入的参数类型与函数内读取的类型一致
 * - 必须通过某种方式（如count参数）告诉函数有多少个可变参数
 */
double findAverage(int count, ...)
{
    int sum{0}; // 使用统一初始化语法，初始化为0

    // va_list 是C语言中用于处理可变参数的特殊类型
    // 它是一个指针，指向栈上的可变参数列表
    std::va_list list;

    /**
     * va_start 宏初始化va_list，使其指向第一个可变参数
     *
     * 参数说明：
     * - 第一个参数：要初始化的va_list变量
     * - 第二个参数：最后一个固定参数（即省略号"..."前面的参数）
     *
     * 工作原理：
     * va_start通过第二个参数的地址来计算第一个可变参数在栈上的位置
     */
    va_start(list, count);

    // 遍历所有可变参数
    for (int arg{0}; arg < count; ++arg)
    {
        /**
         * va_arg 宏从va_list中获取下一个参数
         *
         * 参数说明：
         * - 第一个参数：va_list变量
         * - 第二个参数：要读取的参数类型
         *
         * 工作原理：
         * - 每次调用va_arg都会返回当前指向的参数值
         * - 自动将指针移动到下一个参数的位置
         * - 返回指定类型的值
         *
         * 注意：这里假设所有可变参数都是int类型
         * 如果实际传入的类型不是int，会导致未定义行为
         */
        sum += va_arg(list, int);
    }

    /**
     * va_end 宏清理va_list
     *
     * 作用：
     * - 执行必要的清理工作（在某些平台上可能涉及内存释放）
     * - 将va_list置为无效状态
     * - 必须在函数返回前调用，即使中间发生了异常也要确保调用
     *
     * 最佳实践：使用RAII技术或__try/__finally来确保va_end被调用
     */
    va_end(list);

    // 计算平均值，先转换为double以避免整数除法
    return static_cast<double>(sum) / count;
}

int main()
{
    // 测试用例1：计算5个数字的平均值 (1+2+3+4+5)/5 = 3.0
    std::cout << findAverage(5, 1, 2, 3, 4, 5) << '\n'; // 输出: 3

    // 测试用例2：计算6个数字的平均值 (1+2+3+4+5+6)/6 = 3.5
    std::cout << findAverage(6, 1, 2, 3, 4, 5, 6) << '\n'; // 输出: 3.5

    return 0;
}
/*
As you can see, this function takes a variable number of parameters! Now, let’s take a look at the components that make up this example.
如你所见，这个函数可以接受可变数量的参数！现在，让我们看看构成这个示例的各个组件。

First, we have to include the cstdarg header. This header defines va_list, va_arg, va_start, and va_end, which are macros that we need to use to access the parameters that are part of the ellipsis.
首先，我们需要包含 cstdarg 头文件。该头文件定义了 va_list、va_arg、va_start 和 va_end，这些是我们访问省略号所包含参数时需要用到的宏。

We then declare our function that uses the ellipsis. Remember that the argument list must be one or more fixed parameters. In this case, we’re passing in a single integer that tells us how many numbers to average. The ellipsis always comes last.
接着我们声明使用省略号的函数。请记住，参数列表必须包含一个或多个固定参数。在这个例子中，我们传入一个整数来告知需要计算多少个数字的平均值。省略号始终放在最后。

Note that the ellipsis parameter has no name! Instead, we access the values in the ellipsis through a special type known as va_list. It is conceptually useful to think of va_list as a pointer that points to the ellipsis array. First, we declare a va_list, which we’ve called “list” for simplicity.
注意省略号参数没有名称！相反，我们通过一种名为 va_list 的特殊类型来访问省略号中的值。从概念上讲，将 va_list 视为指向省略号数组的指针会很有帮助。首先，我们声明一个 va_list，为简洁起见将其命名为"list"。

The next thing we need to do is make list point to our ellipsis parameters. We do this by calling va_start(). va_start() takes two parameters: the va_list itself, and the name of the last non-ellipsis parameter in the function. Once va_start() has been called, va_list points to the first parameter in the ellipsis.
接下来我们需要让 `list` 指向我们的可变参数。这通过调用 `va_start()` 实现。`va_start()` 接受两个参数：`va_list` 本身，以及函数中最后一个非可变参数的名称。调用 `va_start()` 后，`va_list` 将指向可变参数列表中的第一个参数。

To get the value of the parameter that va_list currently points to, we use va_arg(). va_arg() also takes two parameters: the va_list itself, and the type of the parameter we’re trying to access. Note that va_arg() also moves the va_list to the next parameter in the ellipsis!
要获取 `va_list` 当前指向的参数值，我们使用 `va_arg()`。`va_arg()` 同样接受两个参数：`va_list` 本身，以及我们要访问的参数类型。注意 `va_arg()` 还会将 `va_list` 移动到可变参数列表中的下一个参数！

Finally, to clean up when we are done, we call va_end(), with va_list as the parameter.
最后，处理完毕后需要清理时，我们调用 `va_end()`，并将 `va_list` 作为参数传入。

Note that va_start() can be called again any time we want to reset the va_list to point to the first parameter in the ellipses again.
请注意，`va_start()` 可以在任意时刻被再次调用，以将 `va_list` 重置为指向可变参数列表中的第一个参数。
*/