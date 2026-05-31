#include <iostream>

// 在情况 1 中，当我们 return p 时，会创建一个临时对象并使用 p 对其进行初始化。
class IntPair
{
private:
    int m_x{};
    int m_y{};

public:
    IntPair(int x, int y)
        : m_x{x}, m_y{y}
    {
    }

    int x() const { return m_x; }
    int y() const { return m_y; }
};

void print(IntPair p)
{
    std::cout << "(" << p.x() << ", " << p.y() << ")\n";
}

// Case 1: Create named variable and return
// 当函数按值返回时，返回的对象是一个临时对象（使用 return 语句中指定的值或对象进行初始化）。
// 与 int 的情况类似，临时类对象在表达式中使用时属于右值。因此，这类对象只能在接受右值表达式的场景中使用。
IntPair ret1()
{
    IntPair p{3, 4};
    return p; // returns temporary object (initialized using p)
}

// Case 2: Create temporary IntPair and return
// 当函数按值返回时，返回的对象是一个临时对象（使用 return 语句中指定的值或对象进行初始化）。
IntPair ret2()
{
    return IntPair{5, 6}; // returns temporary object (initialized using another temporary object)
}
// 当函数按值返回时，返回的对象是一个临时对象（使用 return 语句中指定的值或对象进行初始化）。
//  Case 3: implicitly convert { 7, 8 } to IntPair and return
IntPair ret3()
{
    return {7, 8}; // returns temporary object (initialized using another temporary object)
}

int main()
{
    print(ret1());
    print(ret2());
    print(ret3());

    return 0;
}