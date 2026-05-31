class Base
{
public:
    int m_public{};

protected:
    int m_protected{};

private:
    int m_private{};
};

/*
Base can access its own members without restriction. The public can only access m_public. Derived classes can access m_public and m_protected.
基类可以无限制地访问自己的成员。公有成员只能访问 m_public。派生类可以访问 m_public 和 m_protected。
*/

class D2 : private Base // note: private inheritance
{
    // Private inheritance means:
    // Public inherited members become private
    // Protected inherited members become private
    // Private inherited members stay inaccessible
public:
    int m_public2{};

protected:
    int m_protected2{};

private:
    int m_private2{};
};

/*
D2 can access its own members without restriction. D2 can access Base’s m_public and m_protected members, but not m_private. Because D2 inherited Base privately, m_public and m_protected are now considered private when accessed through D2. This means the public can not access these variables when using a D2 object, nor can any classes derived from D2.
D2 可以无限制地访问自己的成员。D2 可以访问 Base 的 m_public 和 m_protected 成员，但不能访问 m_private。由于 D2 私有继承自 Base，因此通过 D2 访问时，m_public 和 m_protected 现在被视为私有成员。这意味着在使用 D2 对象时，公众无法访问这些变量，任何从 D2 派生的类也无法访问它们。
*/
class D3 : public D2
{
    // Public inheritance means:
    // Public inherited members stay public
    // Protected inherited members stay protected
    // Private inherited members stay inaccessible
public:
    int m_public3{};

protected:
    int m_protected3{};

private:
    int m_private3{};
};

/*
D3 可以无限制地访问自身的成员。D3 可以访问 D2 的 m_public2 和 m_protected2 成员，但不能访问 m_private2。由于 D3 公开继承了 D2，因此通过 D3 访问时，m_public2 和 m_protected2 保持其访问说明符。D3 无法访问 Base 的 m_private（该成员在 Base 中已是私有）。同样也无法访问 Base 的 m_protected 或 m_public，(D3是D2的派生类， D2私有继承自Base)因为这两个成员在被 D2 继承时已变为私有。
*/