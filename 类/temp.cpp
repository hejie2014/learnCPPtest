#include <iostream>
#include <string>

class Yogurt
{
    std::string m_flavor{"vanilla"};

public:
    void setFlavor(std::string_view flavor)
    {
        m_flavor = flavor;
    }

    const std::string &getFlavor() const { return m_flavor; }

    // Worst: member function print() uses direct access to m_flavor when getter exists
    void print() const
    {
        std::cout << "The yogurt has flavor " << m_flavor << '\n';
    }
};

int main()
{
    Yogurt y{};
    y.setFlavor("cherry");
    y.print();

    return 0;
}

// 以上是最糟糕的版本。当已有获取风味的 getter 函数时， print() 成员函数直接访问了 m_flavor 。如果类的实现被更新， print() 很可能也需要修改。 print() 打印的字符串是特定于应用程序的（另一个使用该类的应用程序可能想打印其他内容，这将需要克隆或修改该类）。

#include <iostream>
#include <string>

class Yogurt
{
    std::string m_flavor{"vanilla"};

public:
    void setFlavor(std::string_view flavor)
    {
        m_flavor = flavor;
    }

    const std::string &getFlavor() const { return m_flavor; }

    // Better: member function print() has no direct access to members
    void print(std::string_view prefix) const
    {
        std::cout << prefix << ' ' << getFlavor() << '\n';
    }
};

int main()
{
    Yogurt y{};
    y.setFlavor("cherry");
    y.print("The yogurt has flavor");

    return 0;
}
// 上述版本有所改进，但仍有不足。 print() 仍是成员函数，但至少不再直接访问任何数据成员。若类实现发生变更，仍需评估 print() 是否需要更新（但实际无需更新）。 print() 函数的前缀现已参数化，这使我们能够将前缀移至非成员函数 main() 中。但该函数仍对输出格式施加了限制（例如始终按"前缀+空格+口味+换行"的格式输出）。若特定应用程序的需求无法满足，则需添加其他函数。

#include <iostream>
#include <string>

class Yogurt
{
    std::string m_flavor{"vanilla"};

public:
    void setFlavor(std::string_view flavor)
    {
        m_flavor = flavor;
    }

    const std::string &getFlavor() const { return m_flavor; }
};

// Best: non-member function print() is not part of the class interface
void print(const Yogurt &y)
{
    std::cout << "The yogurt has flavor " << y.getFlavor() << '\n';
}

int main()
{
    Yogurt y{};
    y.setFlavor("cherry");
    print(y);

    return 0;
}

// 上述版本是最佳的。 print() 现在是一个非成员函数，它不再直接访问任何成员。如果类的实现发生变更， print() 完全无需重新评估。此外，每个应用程序都可以提供自己的 print() 函数，按照该应用程序所需的方式精确打印内容。