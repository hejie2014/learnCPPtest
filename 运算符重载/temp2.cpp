#include <iostream>

class MinMax
{
private:
    int m_min{}; // The min value seen so far
    int m_max{}; // The max value seen so far

public:
    MinMax(int min, int max)
        : m_min{min}, m_max{max}
    {
    }

    int getMin() const { return m_min; }
    int getMax() const { return m_max; }

    friend MinMax operator+(const MinMax &m1, const MinMax &m2);
    friend MinMax operator+(const MinMax &m, int value);
    friend MinMax operator+(int value, const MinMax &m);
};

MinMax operator+(const MinMax &m1, const MinMax &m2)
{
    // Get the minimum value seen in m1 and m2
    int min{m1.m_min < m2.m_min ? m1.m_min : m2.m_min};

    // Get the maximum value seen in m1 and m2
    int max{m1.m_max > m2.m_max ? m1.m_max : m2.m_max};

    return MinMax{min, max};
}

MinMax operator+(const MinMax &m, int value)
{
    // Get the minimum value seen in m and value
    int min{m.m_min < value ? m.m_min : value};

    // Get the maximum value seen in m and value
    int max{m.m_max > value ? m.m_max : value};

    return MinMax{min, max};
}

MinMax operator+(int value, const MinMax &m)
{
    // calls operator+(MinMax, int)
    return m + value;
}

int main()
{
    MinMax m1{10, 15};
    MinMax m2{8, 11};
    MinMax m3{3, 12};

    MinMax mFinal{m1 + m2 + 5 + 8 + m3 + 16};
    /*
    1. m1 + m2 ==> 8 , 15
    2. (m1 + m2)  + 5 ===> 5, 15
    3. (m1 + m2) + 5 + 8 ==> 5, 15
    4. (m1 + m2) + 5 + 8 + m3 ==> 3, 15
    5. (m1 + m2) + 5 + 8 + m3 + 16 ==> 3, 16
    */
    std::cout << "Result: (" << mFinal.getMin() << ", " << mFinal.getMax() << ")\n";
    // 3,16

    return 0;
}
/*
我们来更详细地讨论一下“MinMax mFinal { m1 + m2 + 5 + 8 + m3 + 16 }”是如何求值的。记住，operator+是从左到右求值的，所以先计算 m1 + m2。这会调用 operator+(m1, m2)，并返回 MinMax(8, 15)。接着计算 MinMax(8, 15) + 5。这会调用 operator+(MinMax(8, 15), 5)，并返回 MinMax(5, 15)。然后 MinMax(5, 15) + 8 以同样的方式求值，得到 MinMax(5, 15)。接着 MinMax(5, 15) + m3 求值得到 MinMax(3, 15)。最后，MinMax(3, 15) + 16 求值得到 MinMax(3, 16)。这个最终结果被用来初始化 mFinal。
*/