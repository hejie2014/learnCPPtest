/**
 * @file IntArray.h
 * @brief 动态整数数组的头文件声明
 */

#ifndef INTARRAY_H
#define INTARRAY_H

#include <algorithm> // 用于 std::copy_n
#include <cassert>   // 用于 assert()
#include <cstddef>   // 用于 std::size_t

/**
 * @class IntArray
 * @brief 一个自定义的动态整数数组类，支持动态内存分配、拷贝、增删改查等操作。
 */
class IntArray
{
private:
    int m_length{}; // 数组的当前长度
    int *m_data{};  // 指向动态分配数组的指针

public:
    /**
     * @brief 默认构造函数，创建一个空数组
     */
    IntArray() = default;

    /**
     * @brief 带参数的构造函数，根据指定长度分配内存
     * @param length 数组的初始长度
     * @note 如果长度小于0，将触发断言失败
     */
    IntArray(int length) : m_length{length}
    {
        assert(length >= 0);

        if (length > 0)
            m_data = new int[static_cast<std::size_t>(length)]{};
    }

    /**
     * @brief 析构函数，释放动态分配的内存
     */
    ~IntArray()
    {
        delete[] m_data;
        // 我们不需要在这里将 m_data 设为空指针或将 m_length 设为 0，
        // 因为对象在执行完此函数后会被立即销毁
    }

    /**
     * @brief 拷贝构造函数，执行深拷贝
     * @param a 拷贝的源数组对象
     */
    IntArray(const IntArray &a) : IntArray(a.getLength()) // 调用普通构造函数来适当地设置数组大小
    {
        std::copy_n(a.m_data, m_length, m_data); // 复制元素
    }

    /**
     * @brief 拷贝赋值运算符，执行深拷贝
     * @param a 赋值的源数组对象
     * @return 返回当前对象的引用
     */
    IntArray &operator=(const IntArray &a)
    {
        // 自我赋值检查
        if (&a == this)
            return *this;

        // 适当地设置新数组的大小
        reallocate(a.getLength());
        std::copy_n(a.m_data, m_length, m_data); // 复制元素

        return *this;
    }

    /**
     * @brief 清空数组，释放内存并将长度重置为0
     */
    void erase()
    {
        delete[] m_data;
        // 我们需要确保在这里将 m_data 设为空指针，否则它将
        // 指向已释放的内存！
        m_data = nullptr;
        m_length = 0;
    }

    /**
     * @brief 重载下标运算符，访问数组元素
     * @param index 要访问的元素索引
     * @return 返回对应元素的引用
     * @note 如果索引越界，将触发断言失败
     */
    int &operator[](int % 20index)
    {
        assert(index >= 0 && index < m_length);
        return m_data[index];
    }

    /**
     * @brief 重新分配数组大小。任何现有元素将被销毁。此函数运行速度较快。
     * @param newLength 新数组的长度
     */
    void reallocate(int newLength)
    {
        // 首先删除任何现有的元素
        erase();

        // 如果我们的数组现在将为空，则在此处返回
        if (newLength <= 0)
            return;

        // 然后我们必须分配新元素
        m_data = new int[static_cast<std::size_t>(newLength)];
        m_length = newLength;
    }

    /**
     * @brief 调整数组大小。现有元素将被保留。此函数运行速度较慢。
     * @param newLength 新数组的长度
     */
    void resize(int newLength)
    {
        // 如果数组已经是正确的长度，则直接结束
        if (newLength == m_length)
            return;

        // 如果我们要将数组调整为空数组，执行操作并返回
        if (newLength <= 0)
        {
            erase();
            return;
        }

        // 现在我们可以假设 newLength 至少有1个元素。此算法
        // 的工作原理如下：首先我们将分配一个新数组。然后我们
        // 将把现有数组中的元素复制到新数组中。一旦完成，我们
        // 就可以销毁旧数组，并让 m_data 指向新数组。

        // 首先我们必须分配一个新数组
        int *data{new int[static_cast<std::size_t>(newLength)]};

        // 然后我们必须弄清楚要从现有数组复制多少元素到新数组。
        // 我们想要复制的元素数量等于两个数组中较小的一个的长度。
        if (m_length > 0)
        {
            int elementsToCopy{(newLength > m_length) ? m_length : newLength};
            std::copy_n(m_data, elementsToCopy, data); // 复制元素
        }

        // 现在我们可以删除旧数组，因为我们不再需要它了
        delete[] m_data;

        // 并改用新数组！注意，这只是让 m_data 指向
        // 与我们动态分配的新数组相同的地址。因为
        // data 是动态分配的，所以当它离开作用域时不会被销毁。
        m_data = data;
        m_length = newLength;
    }

    /**
     * @brief 在指定索引处插入一个新元素
     * @param value 要插入的值
     * @param index 要插入的位置索引
     */
    void insertBefore(int value, int index)
    {
        // 合理性检查我们的索引值
        assert(index >= 0 && index <= m_length);

        // 首先创建一个比旧数组大一个元素的新数组
        int *data{new int[static_cast<std::size_t>(m_length + 1)]};

        // 复制索引之前的所有元素
        std::copy_n(m_data, index, data);

        // 将我们的新元素插入到新数组中
        data[index] = value;

        // 复制插入元素之后的所有值
        std::copy_n(m_data + index, m_length - index, data + index + 1);

        // 最后，删除旧数组，并改用新数组
        delete[] m_data;
        m_data = data;
        ++m_length;
    }

    /**
     * @brief 移除指定索引处的元素
     * @param index 要移除的元素索引
     */
    void remove(int index)
    {
        // 合理性检查我们的索引值
        assert(index >= 0 && index < m_length);

        // 如果这是数组中剩下的最后一个元素，将数组设为空并退出
        if (m_length == 1)
        {
            erase();
            return;
        }

        // 首先创建一个比旧数组小一个元素的新数组
        int *data{new int[static_cast<std::size_t>(m_length - 1)]};

        // 复制索引之前的所有元素
        std::copy_n(m_data, index, data);

        // 复制移除元素之后的所有值
        std::copy_n(m_data + index + 1, m_length - index - 1, data + index);

        // 最后，删除旧数组，并改用新数组
        delete[] m_data;
        m_data = data;
        --m_length;
    }

    // 为了方便而提供的几个额外函数
    void insertAtBeginning(int value) { insertBefore(value, 0); }  ///< 在数组开头插入元素
    void insertAtEnd(int value) { insertBefore(value, m_length); } ///< 在数组末尾插入元素

    /**
     * @brief 获取数组的当前长度
     * @return 返回数组的长度
     */
    int getLength() const { return m_length; }
};

#endif
