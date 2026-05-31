// 自赋值导致的问题

#include <algorithm> // for std::max and std::copy_n
#include <iostream>

class MyString
{
private:
    char *m_data{};
    int m_length{};

public:
    MyString(const char *data = nullptr, int length = 0)
        : m_length{std::max(length, 0)}
    {
        if (length)
        {
            m_data = new char[static_cast<std::size_t>(length)];
            std::copy_n(data, length, m_data); // copy length elements of data into m_data
        }
    }
    ~MyString()
    {
        delete[] m_data;
    }

    MyString(const MyString &) = default; // some compilers (gcc) warn if you have pointer members but no declared copy constructor

    // Overloaded assignment
    MyString &operator=(const MyString &str);

    friend std::ostream &operator<<(std::ostream &out, const MyString &s);
};

std::ostream &operator<<(std::ostream &out, const MyString &s)
{
    out << s.m_data;
    return out;
}

// A simplistic implementation of operator= (do not use)
MyString &MyString::operator=(const MyString &str)
{
    // if data exists in the current string, delete it
    // 先删除当前对象的数据
    /*
      1. 如果传入的参数和隐式对象是同一个对象，那么在删除当前对象的数据时，会删除传入的参数的数据，导致传入的参数的数据被删除，而传入的参数的指针变成了悬空指针。两个对象的指针指向同一块内存，删除一个对象的数据，另一个对象的指针也指向了被删除的内存，导致悬空指针。
    */

    if (m_data)
        delete[] m_data;
    // 再分配新的内存空间
    m_length = str.m_length;
    m_data = nullptr;

    // allocate a new array of the appropriate length
    // 分配新的内存空间
    if (m_length)
        m_data = new char[static_cast<std::size_t>(str.m_length)];
    // 将str的数据复制到当前对象中
    std::copy_n(str.m_data, m_length, m_data); // copies m_length elements of str.m_data into m_data

    // return the existing object so we can chain this operator
    return *this;
}

int main()
{
    MyString alex("Alex", 5); // Meet Alex
    MyString employee;
    employee = alex;       // Alex is our newest employee
    std::cout << employee; // Say your name, employee

    return 0;
}

int main()
{
    MyString alex{"Alex", 5}; // Meet Alex
    alex = alex;              // Alex is himself
    std::cout << alex;        // Say your name, Alex

    return 0;
}
/*
考虑一下，当隐式对象和传入的参数（str）都是变量 alex 时，重载的 operator= 中会发生什么。在这种情况下，m_data 与 str.m_data 是相同的。首先，函数会检查隐式对象是否已经拥有一个字符串。如果是，则需要将其删除，以避免内存泄漏。在这个例子中，m_data 已被分配，因此函数会删除 m_data。但由于 str 与 *this 是同一个对象，我们想要复制的字符串已经被删除，而 m_data（以及 str.m_data）变成了悬空指针。

Later on, we allocate new memory to m_data (and str.m_data). So when we subsequently copy the data from str.m_data into m_data, we’re copying garbage, because str.m_data was never initialized.
随后，我们为 m_data（以及 str.m_data）分配了新的内存。因此，当我们后续将 str.m_data 中的数据复制到 m_data 时，实际上复制的是垃圾数据，因为 str.m_data 从未被初始化过。
*/

// 检测并处理自我赋值

MyString &MyString::operator=(const MyString &str)
{
    // self-assignment check
    if (this == &str)
        return *this;

    // if data exists in the current string, delete it
    if (m_data)
        delete[] m_data;

    m_length = str.m_length;
    m_data = nullptr;

    // allocate a new array of the appropriate length
    if (m_length)
        m_data = new char[static_cast<std::size_t>(str.m_length)];

    std::copy_n(str.m_data, m_length, m_data); // copies m_length elements of str.m_data into m_data

    // return the existing object so we can chain this operator
    return *this;
}
/*
By checking if the address of our implicit object is the same as the address of the object being passed in as a parameter, we can have our assignment operator just return immediately without doing any other work.
通过检查隐式对象的地址是否与作为参数传入的对象的地址相同，我们可以让赋值操作符立即返回，而不执行任何其他操作。

Because this is just a pointer comparison, it should be fast, and does not require operator== to be overloaded.
由于这仅仅是指针比较，速度应当很快，且无需重载 operator==。
*/

// A better implementation of operator=
Fraction &Fraction::operator=(const Fraction &fraction)
{
    // self-assignment guard
    if (this == &fraction)
        return *this;

    // do the copy
    m_numerator = fraction.m_numerator;     // can handle self-assignment
    m_denominator = fraction.m_denominator; // can handle self-assignment

    // return the existing object so we can chain this operator
    return *this;
}