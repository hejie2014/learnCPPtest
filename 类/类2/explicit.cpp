#include <iostream>

class Dollars
{
private:
    int m_dollars{};

public:
    explicit Dollars(int d) // now explicit
        : m_dollars{d}
    {
    }

    int getDollars() const { return m_dollars; }
};

void print(Dollars d)
{
    std::cout << "$" << d.getDollars();
}

int main()
{
    print(5); // compilation error because Dollars(int) is explicit
              /*
              由于编译器无法再将 Dollars(int) 用作转换构造函数，因此无法找到将 5 转换为 Dollars 的方法。最终，这将导致编译错误。
          
              For constructors with a separate declaration (inside the class) and definition (outside the class), the explicit keyword is used only on the declaration.
              对于具有分离声明（类内部）和定义（类外部）的构造函数， explicit 关键字仅用于声明中。
              */
    return 0;
}