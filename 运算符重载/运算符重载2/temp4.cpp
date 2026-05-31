#include <iostream>

class Cents
{
private:
    int m_cents{};

public:
    Cents(int cents)
        : m_cents{cents}
    {
    }

    friend std::ostream &operator<<(std::ostream &ostr, const Cents &c)
    {
        ostr << c.m_cents;
        return ostr;
    }
};

template <typename T>
const T &max(const T &x, const T &y)
{
    return (x < y) ? y : x;
}

int main()
{
    Cents nickel{5};
    Cents dime{10};

    Cents bigger{max(nickel, dime)};
    std::cout << bigger << " is bigger\n";

    return 0;
}
template <>
const Cents &max(const Cents &x, const Cents &y)
{
    return (x < y) ? y : x;
}
/*
然后它会尝试编译这个函数。看到问题了吗？当 x 和 y 是 Cents 类型时，C++ 不知道如何计算 x < y ！因此，这会产生编译错误。
要解决这个问题，只需为任何我们希望使用 max 的类重载 operator< 即可：
*/
#include <iostream>

class Cents
{
private:
    int m_cents{};

public:
    Cents(int cents)
        : m_cents{cents}
    {
    }

    friend bool operator<(const Cents &c1, const Cents &c2)
    {
        return (c1.m_cents < c2.m_cents);
    }

    friend std::ostream &operator<<(std::ostream &ostr, const Cents &c)
    {
        ostr << c.m_cents;
        return ostr;
    }
};

template <typename T>
const T &max(const T &x, const T &y)
{
    return (x < y) ? y : x;
}

int main()
{
    Cents nickel{5};
    Cents dime{10};

    Cents bigger{max(nickel, dime)};
    std::cout << bigger << " is bigger\n";
    // 10 is bigger
    return 0;
}

// 我们再来看一个函数模板因缺少重载运算符而无法正常工作的例子。
#include <iostream>

template <typename T>
T average(const T *myArray, int numValues)
{
    T sum{0};
    for (int count{0}; count < numValues; ++count)
        sum += myArray[count];

    sum /= numValues;
    return sum;
}

int main()
{
    int intArray[]{5, 3, 2, 1, 4};
    std::cout << average(intArray, 5) << '\n';

    double doubleArray[]{3.12, 3.45, 9.23, 6.34};
    std::cout << average(doubleArray, 4) << '\n';
    /*
    3
     5.535
    */
    return 0;
}

#include <iostream>

template <typename T>
T average(const T *myArray, int numValues)
{
    T sum{0};
    for (int count{0}; count < numValues; ++count)
        sum += myArray[count];

    sum /= numValues;
    return sum;
}

class Cents
{
private:
    int m_cents{};

public:
    Cents(int cents)
        : m_cents{cents}
    {
    }
};

int main()
{

    // 数组元素是 Cents 类型，但 average 函数模板不知道如何计算 Cents + Cents
    Cents centsArray[]{Cents{5}, Cents{10}, Cents{15}, Cents{14}};
    std::cout << average(centsArray, 4) << '\n';
    // error C2679: binary << : no operator found which takes a right-hand operand of type Cents (or there is no acceptable conversion)

    return 0;
}
/*
Remember that average() returns a Cents object, and we are trying to stream that object to std::cout using operator<<. However, we haven’t defined the operator<< for our Cents class yet. Let’s do that:
请记住， average() 返回的是一个 Cents 对象，而我们正尝试使用 operator<< 将该对象流式传输到 std::cout 。然而，我们尚未为 Cents 类定义 operator<< 。现在就来定义它：
*/
#include <iostream>

template <typename T>
T average(const T *myArray, int numValues)
{
    T sum{0};
    for (int count{0}; count < numValues; ++count)
        sum += myArray[count];

    sum /= numValues;
    return sum;
}

class Cents
{
private:
    int m_cents{};

public:
    Cents(int cents)
        : m_cents{cents}
    {
    }

    friend std::ostream &operator<<(std::ostream &out, const Cents &cents)
    {
        out << cents.m_cents << " cents ";
        return out;
    }
};

int main()
{
    Cents centsArray[]{Cents{5}, Cents{10}, Cents{15}, Cents{14}};
    std::cout << average(centsArray, 4) << '\n';
    // error C2676: binary += : Cents does not define this operator or a conversion to a type acceptable to the predefined operator

    return 0;
}
// 这个错误实际上是由我们调用 average(const Cents*, int) 时创建的函数模板实例引起的。请记住，当我们调用模板函数时，编译器会"模板化"出一个函数副本，其中模板类型参数（占位类型）已被函数调用中的实际类型替换。以下是当 T 是 Cents 对象时 average() 的函数模板实例：

#include <iostream>

template <typename T>
T average(const T *myArray, int numValues)
{
    T sum{0};
    for (int count{0}; count < numValues; ++count)
        sum += myArray[count];

    sum /= numValues;
    return sum;
}

class Cents
{
private:
    int m_cents{};

public:
    Cents(int cents)
        : m_cents{cents}
    {
    }

    friend std::ostream &operator<<(std::ostream &out, const Cents &cents)
    {
        out << cents.m_cents << " cents ";
        return out;
    }

    Cents &operator+=(const Cents &cents)
    {
        m_cents += cents.m_cents;
        return *this;
    }

    Cents &operator/=(int x)
    {
        m_cents /= x;
        return *this;
    }
};

int main()
{
    Cents centsArray[]{Cents{5}, Cents{10}, Cents{15}, Cents{14}};
    std::cout << average(centsArray, 4) << '\n';

    return 0;
}
/*
Finally, our code will compile and run! Here is the result:
最终，我们的代码将编译并运行！结果如下：

11 cents
Note that we didn’t have to modify average() at all to make it work with objects of type Cents. We simply had to define the operators used to implement average() for the Cents class, and the compiler took care of the rest!
注意，我们完全不需要修改 average() 就能让它与 Cents 类型的对象一起工作。我们只需要为 Cents 类定义用于实现 average() 的运算符，剩下的工作编译器会自行处理！


*/