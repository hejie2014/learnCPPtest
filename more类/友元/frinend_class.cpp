#include <iostream>

class Storage
{
private:
    int m_nValue{};
    double m_dValue{};

public:
    Storage(int nValue, double dValue)
        : m_nValue{nValue}, m_dValue{dValue}
    {
    }

    // Make the Display class a friend of Storage
    // Display 类是 Storage 的友元， Display 成员可以访问它们有权访问的任何 Storage 对象的私有成员。
    friend class Display;
};

class Display
{
private:
    bool m_displayIntFirst{};

public:
    Display(bool displayIntFirst)
        : m_displayIntFirst{displayIntFirst}
    {
    }

    // Because Display is a friend of Storage, Display members can access the private members of Storage
    // 需要传入一个Storage对象，才能访问私有成员
    void displayStorage(const Storage &storage)
    {
        if (m_displayIntFirst)
            std::cout << storage.m_nValue << ' ' << storage.m_dValue << '\n';
        else // display double first
            std::cout << storage.m_dValue << ' ' << storage.m_nValue << '\n';
    }

    void setDisplayIntFirst(bool b)
    {
        m_displayIntFirst = b;
    }
};

int main()
{
    Storage storage{5, 6.7};
    Display display{false};

    display.displayStorage(storage);

    display.setDisplayIntFirst(true);
    display.displayStorage(storage);

    return 0;
    /*
    首先，即使 Display 是 Storage 的友元， Display 也无法访问 Storage 对象的 *this 指针（因为 *this 实际上是一个函数参数）。
    其次，友元关系不具有互惠性。仅仅因为 Display 是 Storage 的友元，并不意味着 Storage 也是 Display 的友元。如果你希望两个类互为友元，则两者都必须将对方声明为友元。
    类的友谊关系也不具有传递性。如果类 A 是 B 的友元，而 B 是 C 的友元，这并不意味着 A 也是 C 的友元。
    */
}