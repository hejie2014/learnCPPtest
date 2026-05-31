#include <iostream>
#include <string>
#include <string_view>

// ============================================================
// 通用 Pair 类模板
// 用来存储任意两个不同类型的值（键值对）
// ============================================================
template <typename T, typename S>
class Pair
{
private:
    T m_x{}; // 第一个元素，类型为 T
    S m_y{}; // 第二个元素，类型为 S

public:
    // 构造函数：用传入的引用初始化两个成员
    Pair(const T &x, const S &y)
        : m_x{x}, m_y{y}
    {
    }

    // ---------- 非常量版本的访问器 ----------
    // 返回可修改的引用，允许外部修改内部数据
    T &first() { return m_x; }
    S &second() { return m_y; }

    // ---------- 常量版本的访问器 ----------
    // 如果 Pair 对象是 const，则只能调用这两个函数，返回不可修改的 const 引用
    const T &first() const { return m_x; }
    const S &second() const { return m_y; }
};

// ============================================================
// 从 Pair 派生的 StringValuePair 类模板
// 这个类将 Pair 的第一个类型固定为 std::string，
// 第二个类型仍由模板参数 S 决定。
// 实际上它是一个“键为 string，值为任意类型”的 Pair 的别名/封装。
// ============================================================
template <typename S>
class StringValuePair : public Pair<std::string, S>
{
public:
    // 构造函数：
    //   参数 key   是 std::string_view 类型（可以高效接受字符串字面量或 string）
    //   参数 value 是 const S& 类型
    // 注意：std::string_view 不能隐式转换为 std::string（因为这样可能涉及隐式内存分配），
    //       所以必须显式转换。这里使用 static_cast<std::string>(key) 来构造一个临时 string，
    //       然后传递给基类 Pair<std::string, S> 的构造函数。
    StringValuePair(std::string_view key, const S &value)
        : Pair<std::string, S>{static_cast<std::string>(key), value}
    {
    }
};

int main()
{
    // 创建一个 StringValuePair<int> 对象，键为 "Hello"（C 风格字符串自动转为 string_view），值为 5
    StringValuePair<int> svp{"Hello", 5};

    // 通过继承自 Pair 的 first() 和 second() 访问元素
    std::cout << "Pair: " << svp.first() << ' ' << svp.second() << '\n';

    return 0;
}