#include <algorithm>        // for std::copy()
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

    IntArray(std::initializer_list<int> list) :                                         // allow IntArray to be initialized via list initialization
                                                IntArray(static_cast<int>(list.size())) // use delegating constructor to set up initial array
    {
        // Now initialize our array from the list
        std::copy(list.begin(), list.end(), m_data);
    }

    ~IntArray()
    {
        delete[] m_data;
        // we don't need to set m_data to null or m_length to 0 here, since the object will be destroyed immediately after this function anyway
    }

    IntArray(const IntArray &) = delete;                // to avoid shallow copies
    IntArray &operator=(const IntArray &list) = delete; // to avoid shallow copies

    /**
     * @brief 重载赋值运算符，使用初始化列表为IntArray对象赋值
     * @param list 包含整数的初始化列表
     * @return 返回当前对象的引用，以支持连续赋值
     */
    IntArray &operator=(std::initializer_list<int> list)
    {

        // 计算初始化列表的长度
        int length{static_cast<int>(list.size())};
        // 如果新长度与当前数组长度不同，则重新分配内存
        if (length != m_length)
        {
            // 释放原有内存
            delete[] m_data;
            // 更新数组长度
            m_length = length;
            // 分配新内存并初始化为0
            m_data = new int[list.size()]{};
        }

        // 将初始化列表中的元素复制到数组中
        std::copy(list.begin(), list.end(), m_data);

        // 返回当前对象的引用
        return *this;
    }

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

    std::cout << '\n';

    array = {1, 3, 5, 7, 9, 11};

    for (int count{0}; count < array.getLength(); ++count)
        std::cout << array[count] << ' ';

    std::cout << '\n';
    /*                                                                                                         5 4 3 2 1
1 3 5 7 9 11
    */

    return 0;
}