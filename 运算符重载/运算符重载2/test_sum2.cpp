#include <iostream>
#include <cassert> // for assert

class IntArray
{
private:
    int m_length{0};
    // 数组指针
    int *m_array{nullptr};

public:
    explicit IntArray(int length)
        : m_length{length}
    {
        assert(length > 0 && "IntArray length should be a positive integer");
        // 动态分配数组, 初始化为0
        m_array = new int[static_cast<std::size_t>(m_length)]{};
    }

    // Copy constructor that does a deep copy
    // 拷贝构造函数
    IntArray(const IntArray &array)
        : m_length{array.m_length}
    {
        // Allocate a new array
        // 动态分配数组
        m_array = new int[static_cast<std::size_t>(m_length)]{};

        // Copy elements from original array to new array
        // 拷贝数组元素
        for (int count{0}; count < array.m_length; ++count)
            m_array[count] = array.m_array[count];
    }
    // 析构函数
    ~IntArray()
    {
        delete[] m_array;
    }

    // If you're getting crazy values here you probably forgot to do a deep copy in your copy constructor
    // 如何打印数组类型
    friend std::ostream &operator<<(std::ostream &out, const IntArray &array)
    {
        // 遍历打印数组元素
        for (int count{0}; count < array.m_length; ++count)
        {
            out << array.m_array[count] << ' ';
        }
        return out;
    }
    // 下标运算符重载,返回数组元素的引用。以便可以修改数组元素
    int &operator[](const int index)
    {
        assert(index >= 0);
        assert(index < m_length);
        return m_array[index];
    }

    // Assignment operator that does a deep copy
    // 赋值运算符重载
    IntArray &operator=(const IntArray &array)
    {
        // self-assignment guard
        // 防止自赋值
        // if (this == &array)
        //     return *this;

        // If this array already exists, delete it so we don't leak memory
        // 释放原有数组
        delete[] m_array;
        // 获取数组长度
        m_length = array.m_length;

        // Allocate a new array
        // 动态分配数组
        m_array = new int[static_cast<std::size_t>(m_length)]{};

        // Copy elements from original array to new array
        // 拷贝数组元素
        for (int count{0}; count < array.m_length; ++count)
            m_array[count] = array.m_array[count];
        // 返回当前对象
        return *this;
    }
};
// 填充数组
IntArray fillArray()
{
    // 创建一个长度为5的数组
    IntArray a(5);
    a[0] = 5;
    a[1] = 8;
    a[2] = 2;
    a[3] = 3;
    a[4] = 6;

    return a;
}

int main()
{
    IntArray a{fillArray()};

    // If you're getting crazy values here you probably forgot to do a deep copy in your copy constructor
    std::cout << a << '\n';

    auto &ref{a}; // we're using this reference to avoid compiler self-assignment errors
    /*
    // 防止自赋值
        if (this == &array)
            return *this;
    */
    a = ref; // 不会报错；我们使用这个参考来避免编译器自赋值错误

    IntArray b(1);
    b = a;
    // 修改数组a的值;但是b的值不变；两者相互独立
    a[4] = 7; // change value in a, b should not change

    // If you're getting crazy values here you probably forgot to do self-assignment check
    // If b ends in 7, you probably forgot to do a deep copy in your copy assignment
    // 5 8 2 3 6
    //   5 8 2 3 6
    /*
    // 如果你在这里得到疯狂值，你很可能忘记做自赋值检查
   // 如果 b 以 7 结尾，你很可能忘记在你的拷贝赋值中做深度拷贝
    */
    /*
    5 8 2 3 6
 0 0 0 0 0
    */
    std::cout << b << '\n';

    return 0;
}
// 解释
IntArray &operator=(const IntArray &array) // 此时的 array 其实就是自己 (this)
{
    // 步骤 1：释放原内存
    // 因为自己等于自己，这一步直接把你原本存着 5 8 2 3 6 的内存给释放(delete)了！
    // 此时原始数据已经全部丢失！
    delete[] m_array;

    // 步骤 2：获取长度
    m_length = array.m_length; // 5 = 5，没变化

    // 步骤 3：分配新内存 (关键点！！！)
    // 此时申请了一块全新的内存。
    // 注意末尾的 {}，它代表“值初始化”。在 int 数组中，这会把所有元素初始化为 0。
    // 此时，this->m_array 指向了全新的内存，里面是 [0, 0, 0, 0, 0]。
    m_array = new int[static_cast<std::size_t>(m_length)]{};

    // 步骤 4：拷贝数据
    // 准备把 array 的数据拷贝到 this。
    // 但是请记住！此时 array 和 this 是同一个对象！
    // array.m_array 和 this->m_array 指向的是同一个地方，即刚刚在步骤 3 申请的全 0 内存。
    for (int count{0}; count < array.m_length; ++count)
        m_array[count] = array.m_array[count]; // 这相当于 0 = 0，自己拷贝自己

    return *this;
}

/*
因为在 C++ 中，逻辑错误如果不触发非法的内存访问，是不会报错的。
虽然你在步骤 1 删除了原始内存，但在步骤 3 你立刻又申请了一块新的合法内存，并把指针指了过去。在步骤 4 循环读取 array.m_array 时，读取的是新申请的合法内存（全 0），并没有发生“悬空指针(Dangling Pointer)”访问，也没有越界，所以操作系统认为一切正常，程序不会崩溃。它只是引发了一个严重的逻辑错误：数据丢失被清零
*/
/*
第三部分：为什么最终 b 打印出 0 0 0 0 0
在经历了前面的自我赋值后，对象 a 内部的数组已经变成了 0 0 0 0 0。
接着代码执行：
1. IntArray b(1);：创建 b。
2. b = a;：b 对 a 进行深拷贝。因为此时 a 是 0 0 0 0 0，所以 b 也变成了 0 0 0 0 0。
3. a[4] = 7;：把 a 改成了 0 0 0 0 7。因为 b 是深拷贝出来的独立副本，a 的修改不会影响 b。
4. std::cout << b << '\n';：打印 b，所以最终输出了 0 0 0 0 0。
(注：原代码作者在注释中写了：If you're getting crazy values here you probably forgot to do self-assignment check，意思是你应该会得到乱码。但实际上你得到的是 0，这是因为你写了 new int[...] {} 触发了零初始化。如果代码是 new int[...] 没有大括号，你就会得到内存里的垃圾值乱码。)
*/

/*
IntArray& operator= (const IntArray& array)
{
    // 【修复添加】：自我赋值检查
    // 检查对象的内存地址是否相同
    if (this == &array)
        return *this;

    // 如果不是同一个对象，才执行后续的 delete 和 new 操作
    delete[] m_array;

    m_length = array.m_length;

    m_array = new int[static_cast<std::size_t>(m_length)] {};

    for (int count{ 0 }; count < array.m_length; ++count)
        m_array[count] = array.m_array[count];

    return *this;
}
*/