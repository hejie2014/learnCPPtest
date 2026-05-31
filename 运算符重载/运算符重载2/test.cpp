/*
Write a class named MyString that holds a std::string. Overload operator<< to output the string. Overload operator() to return the substring that starts at the index of the first parameter (as a MyString). The length of the substring should be defined by the second parameter.
编写一个名为 MyString 的类，用于存储 std::string 。重载 operator<< 以输出字符串。重载 operator() 以返回从第一个参数索引处开始的子字符串（作为 MyString ）。子字符串的长度应由第二个参数定义。
*/

#include <cassert>
#include <iostream>
#include <string>
#include <string_view>

//  std::string::substr 来获取 std::string 的子字符串。
class MyString
{
private:
    std::string m_string{};

public:
    MyString(std::string_view string = {})
        : m_string{string}
    {
    }

    // operator() 返回从索引 start 开始的长度为 length 的子字符串。
    MyString operator()(int start, int length)
    {
        assert(start >= 0);
        assert(start + length <= static_cast<int>(m_string.length()) && "MyString::operator(int, int): Substring is out of range");
        // 创建一个 MyString 对象，该对象包含从索引 start 开始的长度为 length 的子字符串。
        return MyString{m_string.substr(
            // std::string::substr 的参数是 std::string::size_type 类型，因此需要将 start 和 length 转换为该类型。
            static_cast<std::string::size_type>(start),
            static_cast<std::string::size_type>(length))};
    }

    friend std::ostream &operator<<(std::ostream &out, const MyString &s)
    {
        out << s.m_string;

        return out;
    }
};

int main()
{
    MyString s{"Hello, world!"};
    std::cout << s(7, 5) << '\n'; // start at index 7 and return 5 characters

    return 0;
}

/*
在我们的 operator() 内部， std::string::substr 返回一个 std::string ，这意味着当我们调用它时，实际上是在复制源字符串的一部分。重载后的 operator() 利用这个返回值构造一个新的 MyString ，其中包含一个 std::string 成员，这又会进行一次复制。然后我们将这个 MyString 返回给调用者，从而产生第三次复制。编译器可能会优化掉其中一些复制操作，但至少必须保留一个包含最终子字符串的 std::string 。

We only need a copy of the substring in cases where we intend to modify the substring, or when the substring will outlive the original string. This isn’t typically the case, so we’re making expensive copies that we typically won’t need.
只有在打算修改子字符串，或子字符串的生命周期超过原始字符串时，我们才需要子字符串的副本。但通常情况并非如此，因此我们正在创建通常不需要的昂贵副本。
*/

/*
std::string_view is capable of viewing a substring of an existing string without making a copy. If our operator() were to return a std::string_view, then the caller could use the std::string_view when that suffices, or convert it to a std::string or MyString if they need to modify or persist the substring.
std::string_view 能够查看现有字符串的子串而无需复制。如果我们的 operator() 返回一个 std::string_view ，那么调用者可以在满足需求时使用 std::string_view ，或者在需要修改或持久化子串时将其转换为 std::string 或 MyString 。
*/

/*
Hint: std::string::substr() returns a std::string. std::string_view::substr() returns a std::string_view. Be very careful not to return a dangling std::string_view!.
提示： std::string::substr() 返回 std::string 。 std::string_view::substr() 返回 std::string_view 。请务必小心，不要返回悬空的 std::string_view! 。


Hint: Don’t create any std::string temporaries, as these will be destroyed at the end of the function, and any std::string_view of those std::string will be left dangling.
提示：不要创建任何 std::string 临时变量，因为这些变量会在函数结束时被销毁，而任何指向这些变量的 std::string_view 都将成为悬空指针。

Hint: Creating std::string_view temporaries is okay, as long as they are views of m_string.
提示：创建 std::string_view 临时对象是可以的，只要它们是 m_string 的视图。
*/

#include <cassert>
#include <iostream>
#include <string>
#include <string_view>

class MyString
{
private:
    std::string m_string{};

public:
    MyString(std::string_view string = {})
        : m_string{string}
    {
    }

    std::string_view operator()(int start, int length)
    {
        assert(start >= 0);
        assert(start + length <= static_cast<int>(m_string.length()) && "MyString::operator(int, int): Substring is out of range");

        // Create a std::string_view of m_string, so we can use std::string_view::substr() instead of std::string::substr()
        return std::string_view{m_string}.substr(
            static_cast<std::string_view::size_type>(start),
            static_cast<std::string_view::size_type>(length));
    }

    friend std::ostream &operator<<(std::ostream &out, const MyString &s)
    {
        out << s.m_string;

        return out;
    }
};

int main()
{
    MyString s{"Hello, world!"};
    std::cout << s(7, 5) << '\n'; // start at index 7 and return 5 characters

    return 0;
}
/*
我们进一步探讨 return std::string_view{ m_string }.substr(); 。首先，我们创建一个临时的 std::string_view 对象（ m_string 类型），这成本很低，且允许我们访问 std::string_view 的成员函数。接着，我们在这个临时对象上调用 std::string_view::substr 来获取子字符串（作为 m_string 的非空终止视图）。然后我们将这个视图返回给调用者。由于返回给调用者的 std::string_view 仍然是 m_string 的视图（而 m_string 仍在作用域内），因此返回的 std::string_view 不会悬空。
*/