class Base
{
public:
    int m_public{};

protected:
    int m_protected{};

private:
    int m_private{};
};

class Pub : public Base // note: public inheritance
{
    // Public inheritance means:
    // Public inherited members stay public (so m_public is treated as public)
    // Protected inherited members stay protected (so m_protected is treated as protected)
    // Private inherited members stay inaccessible (so m_private is inaccessible)
public:
    Pub()
    {
        m_public = 1;    // okay: m_public was inherited as public
        m_protected = 2; // okay: m_protected was inherited as protected
        m_private = 3;   // not okay: m_private is inaccessible from derived class
    }
};

int main()
{
    // Outside access uses the access specifiers of the class being accessed.
    Base base;
    base.m_public = 1;    // okay: m_public is public in Base
    base.m_protected = 2; // not okay: m_protected is protected in Base
    base.m_private = 3;   // not okay: m_private is private in Base

    Pub pub;
    pub.m_public = 1;    // okay: m_public is public in Pub
    pub.m_protected = 2; // not okay: m_protected is protected in Pub
    pub.m_private = 3;   // not okay: m_private is inaccessible in Pub

    return 0;
}
// Private inheritance  私有继承

/*
With private inheritance, all members from the base class are inherited as private. This means private members are inaccessible, and protected and public members become private.
在私有继承中，基类的所有成员都以私有方式被继承。这意味着私有成员不可访问，而受保护成员和公有成员则变为私有成员。

Note that this does not affect the way that the derived class accesses members inherited from its parent! It only affects the code trying to access those members through the derived class.
请注意，这并不会影响派生类访问从父类继承的成员的方式！它只影响试图通过派生类访问这些成员的代码。
*/
class Base
{
public:
    int m_public{};

protected:
    int m_protected{};

private:
    int m_private{};
};

class Pri : private Base // note: private inheritance
{
    // Private inheritance means:
    // Public inherited members become private (so m_public is treated as private)
    // Protected inherited members become private (so m_protected is treated as private)
    // Private inherited members stay inaccessible (so m_private is inaccessible)
public:
    Pri()
    {
        m_public = 1;    // okay: m_public is now private in Pri
        m_protected = 2; // okay: m_protected is now private in Pri
        m_private = 3;   // not okay: derived classes can't access private members in the base class
    }
};

int main()
{
    // Outside access uses the access specifiers of the class being accessed.
    // In this case, the access specifiers of base.
    Base base;
    base.m_public = 1;    // okay: m_public is public in Base
    base.m_protected = 2; // not okay: m_protected is protected in Base
    base.m_private = 3;   // not okay: m_private is private in Base
                          // 在私有继承中，基类的所有成员都以私有方式被继承。这意味着私有成员不可访问，而受保护成员和公有成员则变为私有成员。
                          // 请注意，这并不会影响派生类访问从父类继承的成员的方式！它只影响试图通过派生类访问这些成员的代码。
    Pri pri;
    pri.m_public = 1;    // not okay: m_public is now private in Pri
    pri.m_protected = 2; // not okay: m_protected is now private in Pri
    pri.m_private = 3;   // not okay: m_private is inaccessible in Pri

    return 0;
}

/*
To summarize in table form:
以表格形式总结如下：

Access specifier in base class
基类中的访问说明符	Access specifier when inherited privately
私有继承时的访问说明符
Public  公有	Private  私有
Protected  受保护的	Private  私有
Private  私有	Inaccessible  不可访问
Private inheritance can be useful when the derived class has no obvious relationship to the base class, but uses the base class for implementation internally. In such a case, we probably don’t want the public interface of the base class to be exposed through objects of the derived class (as it would be if we inherited publicly).
私有继承在派生类与基类没有明显关系，但内部使用基类进行实现时非常有用。在这种情况下，我们可能不希望基类的公共接口通过派生类的对象暴露出来（如果采用公有继承就会如此）。

In practice, private inheritance is rarely used.
在实践中，私有继承很少被使用。
*/