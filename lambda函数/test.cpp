int i{};
static int j{};

int getValue()
{
    return 0;
}

int main()
{
    int a{};
    constexpr int b{};
    static int c{};
    static constexpr int d{};
    const int e{};
    const int f{getValue()};
    static const int g{};
    static const int h{getValue()};

    []()
    {
        // Try to use the variables without explicitly capturing them.
        a; // 否。 a 具有自动存储期。
        b; // 是。 b 可在常量表达式中使用。
        c; // 是。 c 具有静态存储期。
        d; // 是。
        e; // Yes.是的。 e 可在常量表达式中使用。
        f; // 不。 f 的值依赖于 getValue ，这可能需要课程运行。
        g; // es.  是的。
        h; // 是的。 h 具有静态存储期。
        i; // 是的。 i 是一个全局变量。
        j; // 是的。 j 在整个文件中都可访问。
    }();

    return 0;
}