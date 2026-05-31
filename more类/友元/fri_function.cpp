#include <iostream>

class Display; // forward declaration for class Display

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

    // Make the Display::displayStorage member function a friend of the Storage class
    // 将 Display::displayStorage 设为友元成员函数;而不是整个Display类；
    friend void Display::displayStorage(const Storage &storage); // error: Storage hasn't seen the full definition of class Display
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

    void displayStorage(const Storage &storage)
    {
        if (m_displayIntFirst)
            std::cout << storage.m_nValue << ' ' << storage.m_dValue << '\n';
        else // display double first
            std::cout << storage.m_dValue << ' ' << storage.m_nValue << '\n';
    }
};

int main()
{
    Storage storage{5, 6.7};
    Display display{false};
    display.displayStorage(storage);

    return 0;
}

/*
然而，事实证明这行不通。要将单个成员函数设为友元，编译器必须已经看到该友元成员函数所属类的完整定义（而不仅仅是前向声明）。由于类 Storage 尚未看到类 Display 的完整定义，编译器会在我们尝试将该成员函数设为友元的位置报错。
幸运的是，这很容易解决：只需将类 Display 的定义移到类 Storage 的定义之前（可以在同一文件中移动，或者将 Display 的定义移至头文件，并在定义 Storage 之前 #include 该头文件）。

*/
#include <iostream>

class Display
{
private:
    bool m_displayIntFirst{};

public:
    Display(bool displayIntFirst)
        : m_displayIntFirst{displayIntFirst}
    {
    }

    void displayStorage(const Storage &storage) // compile error: compiler doesn't know what a Storage is
    {
        if (m_displayIntFirst)
            std::cout << storage.m_nValue << ' ' << storage.m_dValue << '\n';
        else // display double first
            std::cout << storage.m_dValue << ' ' << storage.m_nValue << '\n';
    }
};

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

    // Make the Display::displayStorage member function a friend of the Storage class
    friend void Display::displayStorage(const Storage &storage); // okay now
};

int main()
{
    Storage storage{5, 6.7};
    Display display{false};
    display.displayStorage(storage);

    return 0;
}
/*
然而，我们现在遇到了另一个问题。由于成员函数 Display::displayStorage() 将 Storage 作为引用参数使用，而我们刚刚将 Storage 的定义移到了 Display 的定义之后，编译器会报错，表示它不知道 Storage 是什么。我们无法通过重新调整定义顺序来解决这个问题，因为那样会撤销我们之前的修复。
幸运的是，这个问题也可以通过几个简单的步骤解决。首先，我们可以添加 class Storage 的前向声明，这样编译器在看到类的完整定义之前就能接受对 Storage 的引用。
其次，我们可以将 Display::displayStorage() 的定义移出类，放在 Storage 类的完整定义之后。

*/
#include <iostream>

class Storage; // forward declaration for class Storage

class Display
{
private:
    bool m_displayIntFirst{};

public:
    Display(bool displayIntFirst)
        : m_displayIntFirst{displayIntFirst}
    {
    }

    void displayStorage(const Storage &storage); // forward declaration for Storage needed for reference here
};

class Storage // full definition of Storage class
{
private:
    int m_nValue{};
    double m_dValue{};

public:
    Storage(int nValue, double dValue)
        : m_nValue{nValue}, m_dValue{dValue}
    {
    }

    // Make the Display::displayStorage member function a friend of the Storage class
    // Requires seeing the full definition of class Display (as displayStorage is a member)
    friend void Display::displayStorage(const Storage &storage);
};

// Now we can define Display::displayStorage
// Requires seeing the full definition of class Storage (as we access Storage members)
void Display::displayStorage(const Storage &storage)
{
    if (m_displayIntFirst)
        std::cout << storage.m_nValue << ' ' << storage.m_dValue << '\n';
    else // display double first
        std::cout << storage.m_dValue << ' ' << storage.m_nValue << '\n';
}

int main()
{
    Storage storage{5, 6.7};
    Display display{false};
    display.displayStorage(storage);

    return 0;
}
/*
现在一切都能正确编译：对 class Storage 的前向声明足以满足 Display 类内部对 Display::displayStorage() 的声明； Display 的完整定义满足了将 Display::displayStorage() 声明为 Storage 的友元；而类 Storage 的完整定义也足以满足成员函数 Display::displayStorage() 的定义。
如果这有点令人困惑，请参阅上面程序中的注释。关键点在于，类的前向声明满足了对该类的引用。然而，要访问类的成员，编译器必须已经看到完整的类定义。

如果这看起来很麻烦——确实如此。幸运的是，这种繁琐的操作之所以必要，仅仅是因为我们试图将所有内容放在一个文件中。更好的解决方案是将每个类的定义放在独立的头文件中，并将成员函数的定义放在对应的 .cpp 文件中。这样一来，所有类的定义在 .cpp 文件中就都可用了，无需对类或函数进行任何重新排列！
*/