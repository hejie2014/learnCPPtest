/*
When a compiler sees an initializer list, it automatically converts it into an object of type std::initializer_list. Therefore, if we create a constructor that takes a std::initializer_list parameter, we can create objects using the initializer list as an input.
当编译器看到初始化列表时，会自动将其转换为 std::initializer_list 类型的对象。因此，如果我们创建一个接受 std::initializer_list 参数的构造函数，就可以使用初始化列表作为输入来创建对象。

std::initializer_list lives in the <initializer_list> header.
std::initializer_list 位于 <initializer_list> 头文件中。

There are a few things to know about std::initializer_list. Much like std::array or std::vector, you have to tell std::initializer_list what type of data the list holds using angled brackets, unless you initialize the std::initializer_list right away. Therefore, you’ll almost never see a plain std::initializer_list. Instead, you’ll see something like std::initializer_list<int> or std::initializer_list<std::string>.
关于 std::initializer_list，有几点需要了解。与 std::array 或 std::vector 类似，除非立即初始化 std::initializer_list，否则必须使用尖括号告知其列表所持有的数据类型。因此，你几乎不会看到单纯的 std::initializer_list，而是会看到类似 std::initializer_list<int> 或 std::initializer_list<std::string> 这样的形式。

Second, std::initializer_list has a (misnamed) size() function which returns the number of elements in the list. This is useful when we need to know the length of the list passed in.
其次，`std::initializer_list` 有一个（命名不当的）`size()` 函数，用于返回列表中元素的数量。当我们需要知道传入列表的长度时，这个函数非常有用。

Third, std::initializer_list is often passed by value. Much like std::string_view, std::initializer_list is a view. Copying a std::initializer_list does not copy the elements in the list.
第三，`std::initializer_list` 通常按值传递。与 `std::string_view` 类似，`std::initializer_list` 是一个视图。复制 `std::initializer_list` 并不会复制列表中的元素。

Let’s take a look at updating our IntArray class with a constructor that takes a std::initializer_list.
让我们来看看如何更新我们的 IntArray 类，使其包含一个接受 std::initializer_list 的构造函数。
*/

#include <algorithm>        // for std::copy
#include <cassert>          // for assert()
#include <initializer_list> // for std::initializer_list
#include <iostream>

class IntArray
{
private:
    int m_length{};
    int *m_data{};

public:
    IntArray() = default;

    IntArray(int length)
        : m_length{length}, m_data{new int[static_cast<std::size_t>(length)]{}}
    {
    }

    /*
    ：我们通过委托构造函数将 IntArray 的内存分配委托给另一个构造函数（以减少冗余代码）。这个构造函数需要知道数组的长度，因此我们传入 list.size()，它包含列表中元素的数量。注意，list.size()返回的是 size_t 类型（无符号类型），因此这里需要将其转换为有符号整数。
    */
    IntArray(std::initializer_list<int> list)     // allow IntArray to be initialized via list initialization
        : IntArray(static_cast<int>(list.size())) // use delegating constructor to set up initial array
    {
        // Now initialize our array from the list
        std::copy(list.begin(), list.end(), m_data);
    }

    ~IntArray()
    {
        delete[] m_data;
        // we don't need to set m_data to null or m_length to 0 here, since the object will be destroyed immediately after this function anyway
    }

    // 删除拷贝构造函数和赋值运算符，以避免浅拷贝
    IntArray(const IntArray &) = delete;                // to avoid shallow copies
    IntArray &operator=(const IntArray &list) = delete; // to avoid shallow copies

    // 下标运算符重载
    int &operator[](int index)
    {
        assert(index >= 0 && index < m_length);
        return m_data[index];
    }

    int getLength() const { return m_length; }
};

int main()
{
    IntArray array{5, 4, 3, 2, 1}; // initializer list
    for (int count{0}; count < array.getLength(); ++count)
        std::cout << array[count] << ' ';

    return 0;
}