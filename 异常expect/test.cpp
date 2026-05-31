#include <cstddef>   // for std::size_t
#include <exception> // for std::exception
#include <iostream>
#include <limits>
#include <string> // for this example

int main()
{
    try
    {
        // Your code using standard library goes here
        // We'll trigger one of these exceptions intentionally for the sake of the example
        std::string s;
        s.resize(std::numeric_limits<std::size_t>::max()); // will trigger a std::length_error or allocation exception
    }
    // This handler will catch std::exception and all the derived exceptions too
    catch (const std::exception &exception)
    {
        std::cerr << "Standard exception: " << exception.what() << '\n';
    }

    return 0;
}
// Standard exception: basic_string::_M_replace_aux

/*
On the author’s machine, the above program prints:
在作者的机器上，上述程序输出：

Standard exception: string too long
The above example should be pretty straightforward. The one thing worth noting is that std::exception has a virtual member function named what() that returns a C-style string description of the exception. Most derived classes override the what() function to change the message. Note that this string is meant to be used for descriptive text only -- do not use it for comparisons, as it is not guaranteed to be the same across compilers.
上面的例子应该相当直接明了。有一点值得注意：std::exception 有一个名为 what() 的虚成员函数，它会返回一个 C 风格字符串来描述该异常。大多数派生类会重写 what() 函数来改变消息内容。请注意，这个字符串仅用于描述性文本——不要用它进行比较，因为不同编译器之间无法保证其内容一致。
*/

try
{
    // code using standard library goes here
}
// This handler will catch std::length_error (and any exceptions derived from it) here
catch (const std::length_error &exception)
{
    std::cerr << "You ran out of memory!" << '\n';
}
// This handler will catch std::exception (and any exception derived from it) that fall
// through here
catch (const std::exception &exception)
{
    std::cerr << "Standard exception: " << exception.what() << '\n';
}

#include <exception> // for std::exception
#include <iostream>
#include <stdexcept> // for std::runtime_error

int main()
{
    try
    {
        throw std::runtime_error("Bad things happened");
    }
    // This handler will catch std::exception and all the derived exceptions too
    catch (const std::exception &exception)
    {
        std::cerr << "Standard exception: " << exception.what() << '\n';
    }

    return 0;
}
// Standard exception: Bad things happened