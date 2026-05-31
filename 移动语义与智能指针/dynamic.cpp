#include <cstddef> // for std::size_t

template <typename T>
class DynamicArray
{
private:
    T *m_array{};
    int m_length{};

    void alloc(int length)
    {
        m_array = new T[static_cast<std::size_t>(length)];
        m_length = length;
    }

public:
    DynamicArray(int length)
    {
        alloc(length);
    }

    ~DynamicArray()
    {
        delete[] m_array;
    }

    // Copy constructor
    DynamicArray(const DynamicArray &arr)
    {
        alloc(arr.m_length);
        std::copy_n(arr.m_array, m_length, m_array); // copy m_length elements from arr to m_array
    }

    // Copy assignment
    DynamicArray &operator=(const DynamicArray &arr)
    {
        if (&arr == this)
            return *this;

        delete[] m_array;

        alloc(arr.m_length);

        std::copy_n(arr.m_array, m_length, m_array); // copy m_length elements from arr to m_array

        return *this;
    }

    int getLength() const { return m_length; }
    T &operator[](int index) { return m_array[index]; }
    const T &operator[](int index) const { return m_array[index]; }
};
#include <algorithm> // for std::copy_n
#include <chrono>    // for std::chrono functions
#include <iostream>

// Uses the above DynamicArray class

class Timer
{
private:
    // Type aliases to make accessing nested type easier
    using Clock = std::chrono::high_resolution_clock;
    using Second = std::chrono::duration<double, std::ratio<1>>;

    std::chrono::time_point<Clock> m_beg{Clock::now()};

public:
    void reset()
    {
        m_beg = Clock::now();
    }

    double elapsed() const
    {
        return std::chrono::duration_cast<Second>(Clock::now() - m_beg).count();
    }
};

// Return a copy of arr with all of the values doubled
DynamicArray<int> cloneArrayAndDouble(const DynamicArray<int> &arr)
{
    DynamicArray<int> dbl(arr.getLength());
    for (int i = 0; i < arr.getLength(); ++i)
        dbl[i] = arr[i] * 2;

    return dbl;
}

int main()
{
    Timer t;

    DynamicArray<int> arr(1000000);

    for (int i = 0; i < arr.getLength(); i++)
        arr[i] = i;

    arr = cloneArrayAndDouble(arr);

    std::cout << t.elapsed();
}
/*
On one of the author’s machines, in release mode, this program executed in 0.00825559 seconds.
在作者的一台机器上，以发布模式运行时，该程序执行耗时 0.00825559 秒。

Now let’s update DynamicArray by replacing the copy constructor and copy assignment with a move constructor and move assignment, and then run the program again:
现在让我们更新 DynamicArray ，将拷贝构造函数和拷贝赋值替换为移动构造函数和移动赋值，然后重新运行程序：
*/
#include <cstddef> // for std::size_t

template <typename T>
class DynamicArray
{
private:
    T *m_array{};
    int m_length{};

    void alloc(int length)
    {
        m_array = new T[static_cast<std::size_t>(length)];
        m_length = length;
    }

public:
    DynamicArray(int length)
    {
        alloc(length);
    }

    ~DynamicArray()
    {
        delete[] m_array;
    }

    // Copy constructor
    DynamicArray(const DynamicArray &arr) = delete;

    // Copy assignment
    DynamicArray &operator=(const DynamicArray &arr) = delete;

    // Move constructor
    DynamicArray(DynamicArray &&arr) noexcept
        : m_array{arr.m_array}, m_length{arr.m_length}
    {
        arr.m_length = 0;
        arr.m_array = nullptr;
    }

    // Move assignment
    DynamicArray &operator=(DynamicArray &&arr) noexcept
    {
        if (&arr == this)
            return *this;

        delete[] m_array;

        m_length = arr.m_length;
        m_array = arr.m_array;
        arr.m_length = 0;
        arr.m_array = nullptr;

        return *this;
    }

    int getLength() const { return m_length; }
    T &operator[](int index) { return m_array[index]; }
    const T &operator[](int index) const { return m_array[index]; }
};

#include <iostream>
#include <chrono> // for std::chrono functions

class Timer
{
private:
    // Type aliases to make accessing nested type easier
    using Clock = std::chrono::high_resolution_clock;
    using Second = std::chrono::duration<double, std::ratio<1>>;

    std::chrono::time_point<Clock> m_beg{Clock::now()};

public:
    void reset()
    {
        m_beg = Clock::now();
    }

    double elapsed() const
    {
        return std::chrono::duration_cast<Second>(Clock::now() - m_beg).count();
    }
};

// Return a copy of arr with all of the values doubled
DynamicArray<int> cloneArrayAndDouble(const DynamicArray<int> &arr)
{
    DynamicArray<int> dbl(arr.getLength());
    for (int i = 0; i < arr.getLength(); ++i)
        dbl[i] = arr[i] * 2;

    return dbl;
}

int main()
{
    Timer t;

    DynamicArray<int> arr(1000000);

    for (int i = 0; i < arr.getLength(); i++)
        arr[i] = i;

    arr = cloneArrayAndDouble(arr);

    std::cout << t.elapsed();
}
/*
On the same machine, this program executed in 0.0056 seconds.
在同一台机器上，该程序执行耗时 0.0056 秒。

Comparing the runtime of the two programs, (0.00825559 - 0.0056) / 0.00825559 * 100 = 32.1% faster!
比较两个程序的运行时间，(0.00825559 - 0.0056) / 0.00825559 * 100 = 快 32.1%！
*/

#include <iostream>
#include <string>
#include <string_view>

class Name
{
private:
    std::string m_name{};

public:
    Name(std::string_view name) : m_name{name}
    {
    }

    // 禁用拷贝构造函数，防止对象被拷贝
    Name(const Name &name) = delete;
    // 禁用拷贝赋值运算符，防止对象被赋值
    Name &operator=(const Name &name) = delete;
    // 禁用移动构造函数，防止对象被移动
    Name(Name &&name) = delete;
    // 禁用移动赋值运算符，防止对象被移动赋值
    Name &operator=(Name &&name) = delete;

    // 获取名称的const引用，确保外部不能修改内部数据
    const std::string &get() const { return m_name; }
};

int main()
{
    Name n1{"Alex"};
    n1 = Name{"Joe"}; // error: move assignment deleted

    std::cout << n1.get() << '\n';

    return 0;
}