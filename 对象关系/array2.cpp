#pragma once       // 防止头文件被重复包含（现代替代 #ifndef 的方式）
#include <cassert> // 断言，用于调试时检查条件
#include <cstddef> // for std::size_t
#include <memory>  // std::unique_ptr, std::make_unique
#include <vector>
#include <algorithm> // std::copy_n

class IntArray
{
private:
    // 使用 std::size_t 表示长度，保证非负且足够大的范围
    std::size_t m_length{};
    // 使用智能指针 std::unique_ptr<int[]> 管理动态数组，自动释放内存，避免内存泄漏
    // 注意：这里用 int[] 特化版本，支持下标访问，并会调用 delete[]
    std::unique_ptr<int[]> m_data{};

public:
    // 默认构造函数：创建一个空数组（长度0，智能指针默认初始化为空）
    IntArray() = default;

    // 带长度的构造函数
    IntArray(std::size_t length)
        : m_length{length}
    {
        // 注意：assert 用于调试，条件失败时终止程序；由于 m_length 是无符号类型，length >= 0 永远为真，此处可省略
        assert(length >= 0);
        if (length > 0)
            // make_unique<int[]> 分配动态数组并返回 unique_ptr，保证异常安全
            m_data = std::make_unique<int[]>(length);
    }

    // 拷贝构造函数：使用委托构造，然后拷贝数据
    IntArray(const IntArray &a)
        : IntArray(a.getLength()) // 委托给普通构造函数，分配相同大小的数组
    {
        // 使用 get() 获取原始指针进行拷贝，目标也是原始指针
        std::copy_n(a.m_data.get(), m_length, m_data.get());
    }

    // 移动构造函数：从临时对象“窃取”资源，避免不必要的拷贝
    IntArray(IntArray &&a) noexcept
        : m_length{a.m_length}, m_data{std::move(a.m_data)} // 移动智能指针所有权，a.m_data 变为空
    {
        // 将源对象置于有效但未指定的状态（这里清空）
        a.m_length = 0;
        a.m_data = nullptr; // 实际上移动后已经为 nullptr，显式设置更清晰
    }

    // 拷贝赋值运算符
    IntArray &operator=(const IntArray &a)
    {
        // 自我赋值检查
        if (&a == this)
            return *this;

        // 重新分配内存（使用 reallocate 快速清空并重建）
        reallocate(a.getLength());
        std::copy_n(a.m_data.get(), m_length, m_data.get());
        return *this;
    }

    // 移动赋值运算符
    IntArray &operator=(IntArray &&a) noexcept
    {
        // 防止自我移动
        if (&a == this)
            return *this;

        // 直接接管源对象的资源，释放当前对象原有资源（unique_ptr 的 move 赋值会自动处理）
        m_length = a.m_length;
        m_data = std::move(a.m_data);
        // 将源对象置于空状态
        a.m_length = 0;
        a.m_data = nullptr; // 防御性编程：虽然 move 后通常为 nullptr，显式重置更安全清晰

        return *this;
    }

    // 清空数组：释放资源并重置长度
    void erase()
    {
        m_data = nullptr; // unique_ptr 自动释放原来指向的数组
        m_length = 0;
    }

    // 下标运算符（可修改）：返回元素引用，允许读写
    int &operator[](std::size_t index)
    {
        // 断言确保索引有效（由于 index 是无符号类型，index >= 0 恒成立，可简化）
        assert(index >= 0 && index < m_length);
        return m_data[index]; // unique_ptr<int[]> 支持下标访问
    }

    // 重新分配大小（快速操作）：清空后分配新数组，旧元素全部丢失
    void reallocate(std::size_t newLength)
    {
        erase();
        if (newLength <= 0)
            return;

        m_data = std::make_unique<int[]>(newLength);
        m_length = newLength;
    }

    // 调整大小（慢速操作）：保留尽可能多的现有元素
    void resize(std::size_t newLength)
    {
        if (newLength == m_length)
            return;

        // 如果新长度为 0，直接清空返回
        if (newLength == 0) // 注意：原先条件 newLength <= 0 对 size_t 无意义，改为 == 0
        {
            erase();
            return;
        }

        // 创建一个指定大小的临时智能指针管理的新数组
        std::unique_ptr<int[]> data{std::make_unique<int[]>(newLength)};

        if (m_length > 0)
        {
            // 计算需要复制的元素数量：取新旧长度中较小的
            std::size_t elementsToCopy{(newLength > m_length) ? m_length : newLength};
            std::copy_n(m_data.get(), elementsToCopy, data.get());
        }

        // 将新数组的所有权转移给 m_data，旧数组自动释放
        m_data = std::move(data);
        m_length = newLength;
    }

    // 在指定索引前插入元素
    void insertBefore(int value, std::size_t index)
    {
        // 索引可以等于 m_length，表示在末尾插入
        assert(index <= m_length);

        // 分配比原数组大1的新数组
        std::unique_ptr<int[]> data{std::make_unique<int[]>(m_length + 1)};

        // 拷贝索引之前的元素
        std::copy_n(m_data.get(), index, data.get());

        // 在索引位置放入新元素
        data[index] = value;

        // 拷贝索引及之后的元素到新数组（后移一位）
        std::copy_n(m_data.get() + index, m_length - index, data.get() + index + 1);

        // 接管新数组，长度加1
        m_data = std::move(data);
        ++m_length;
    }

    // 删除指定索引处的元素
    void remove(std::size_t index)
    {
        // 索引必须有效
        assert(index < m_length);

        // 如果只剩一个元素，直接清空
        if (m_length == 1)
        {
            erase();
            return;
        }

        // 分配比原数组小1的新数组
        std::unique_ptr<int[]> data{std::make_unique<int[]>(m_length - 1)};

        // 拷贝索引之前的元素
        std::copy_n(m_data.get(), index, data.get());

        // 跳过被删元素，拷贝其后的所有元素
        std::copy_n(m_data.get() + index + 1, m_length - index - 1, data.get() + index);

        // 接管新数组，长度减1
        m_data = std::move(data);
        --m_length;
    }

    // 便捷函数：在开头插入
    void insertAtBeginning(int value) { insertBefore(value, 0); }
    // 便捷函数：在末尾插入
    void insertAtEnd(int value) { insertBefore(value, m_length); }

    // 获取数组长度（const 成员函数）
    std::size_t getLength() const { return m_length; }
};