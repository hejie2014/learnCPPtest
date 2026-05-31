#include <iostream>

template <typename T, int size> // size is a template non-type parameter
class StaticArray
{
private:
    T m_array[size]{};

public:
    T *getArray() { return m_array; }

    const T &operator[](int index) const { return m_array[index]; }
    T &operator[](int index) { return m_array[index]; }
};

template <typename T, int size>
void print(const StaticArray<T, size> &array)
{
    for (int count{0}; count < size; ++count)
        std::cout << array[count] << ' ';
}

int main()
{
    // declare an int array
    StaticArray<int, 4> int4{};
    int4[0] = 0;
    int4[1] = 1;
    int4[2] = 2;
    int4[3] = 3;

    // Print the array
    print(int4);

    return 0;
}

//
#include <algorithm>
#include <iostream>
#include <string_view>

template <typename T, int size> // size is the expression parameter
class StaticArray
{
private:
    // The expression parameter controls the size of the array
    T m_array[size]{};

public:
    T *getArray() { return m_array; }

    const T &operator[](int index) const { return m_array[index]; }
    T &operator[](int index) { return m_array[index]; }
};

template <typename T, int size>
void print(const StaticArray<T, size> &array)
{
    for (int count{0}; count < size; ++count)
        std::cout << array[count] << ' ';
}

// Override print() for fully specialized StaticArray<char, 14>
template <>
void print(const StaticArray<char, 14> &array)
{
    for (int count{0}; count < 14; ++count)
        std::cout << array[count];
}

int main()
{
    // Declare a char array
    StaticArray<char, 14> char14{};

    // Copy some data into it
    constexpr std::string_view hello{"Hello, world!"};
    std::copy_n(hello.begin(), hello.size(), char14.getArray());

    // Print the array
    print(char14);

    return 0;
}
/*
As you can see, we’ve now provided an overloaded print function for fully specialized StaticArray<char, 14>. Indeed, this prints:
如您所见，我们现在为完全特化的 StaticArray<char, 14> 提供了一个重载的 print 函数。确实，输出结果为：

Hello, world!
Although this solves the issue of making sure print() can be called with a StaticArray<char, 14>, it brings up another problem: using full template specialization means we have to explicitly define the length of the array this function will accept! Consider the following example:
尽管这解决了确保 `print()` 能够接收 ` StaticArray<char, 14> ` 的问题，但同时也带来了另一个麻烦：使用完全模板特化意味着我们必须显式定义该函数所能接受的数组长度！请看以下示例：
*/

#include <algorithm>
#include <iostream>
#include <string_view>

template <typename T, int size> // size is the expression parameter
class StaticArray
{
private:
    // The expression parameter controls the size of the array
    T m_array[size]{};

public:
    T *getArray() { return m_array; }

    const T &operator[](int index) const { return m_array[index]; }
    T &operator[](int index) { return m_array[index]; }
};

template <typename T, int size>
void print(const StaticArray<T, size> &array)
{
    for (int count{0}; count < size; ++count)
        std::cout << array[count] << ' ';
}

// overload of print() function for partially specialized StaticArray<char, size>
template <int size>
void print(const StaticArray<char, size> &array)
{
    for (int count{0}; count < size; ++count)
        std::cout << array[count];
}

int main()
{
    // Declare an char array of size 14
    StaticArray<char, 14> char14{};

    // Copy some data into it
    constexpr std::string_view hello14{"Hello, world!"};
    std::copy_n(hello14.begin(), hello14.size(), char14.getArray());

    // Print the array
    print(char14);

    std::cout << ' ';

    // Now declare an char array of size 12
    StaticArray<char, 12> char12{};

    // Copy some data into it
    constexpr std::string_view hello12{"Hello, mom!"};
    std::copy_n(hello12.begin(), hello12.size(), char12.getArray());

    // Print the array
    print(char12);

    return 0;
}