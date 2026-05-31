#include <iostream>
#include <string_view>

class Base
{
public:
    // This version of getThis() returns a pointer to a Base class
    virtual Base *getThis()
    {
        std::cout << "called Base::getThis()\n";
        return this;
    }
    void printType() { std::cout << "returned a Base\n"; }
};

class Derived : public Base
{
public:
    /*
    有一种特殊情况，派生类的虚函数覆盖可以拥有与基类不同的返回类型，但仍被视为匹配的覆盖。如果虚函数的返回类型是指向某个类的指针或引用，那么覆盖函数可以返回指向派生类的指针或引用。这被称为协变返回类型。以下是一个示例：
    */
    // Normally override functions have to return objects of the same type as the base function
    // However, because Derived is derived from Base, it's okay to return Derived* instead of Base*
    Derived *getThis() override
    {
        std::cout << "called Derived::getThis()\n";
        return this;
    }
    void printType() { std::cout << "returned a Derived\n"; }
};

int main()
{
    Derived d{};
    Base *b{&d};
    d.getThis()->printType();  // calls Derived::getThis(), returns a Derived*, calls Derived::printType
    b->getThis()->printType(); // calls Derived::getThis(), returns a Base*, calls Base::printType

    return 0;
}
/*
called Derived::getThis()
returned a Derived
called Derived::getThis()
returned a Base

One interesting note about covariant return types: C++ can’t dynamically select types, so you’ll always get the type that matches the actual version of the function being called.
关于协变返回类型的一个有趣说明：C++无法动态选择类型，因此你始终会获得与所调用函数的实际版本相匹配的类型。

In the above example, we first call d.getThis(). Since d is a Derived, this calls Derived::getThis(), which returns a Derived*. This Derived* is then used to call non-virtual function Derived::printType().
在上面的例子中，我们首先调用 d.getThis()。由于 d 是 Derived 类型，这会调用 Derived::getThis()，返回一个 Derived* 。然后这个 Derived* 被用来调用非虚函数 Derived::printType()。

Now the interesting case. We then call b->getThis(). Variable b is a Base pointer to a Derived object. Base::getThis() is a virtual function, so this calls Derived::getThis(). Although Derived::getThis() returns a Derived*, because Base version of the function returns a Base*, the returned Derived* is upcast to a Base*. Because Base::printType() is non-virtual, Base::printType() is called.
现在来看一个有趣的例子。我们调用 `b->getThis()`。变量 `b` 是一个指向 `Derived` 对象的 `Base` 指针。`Base::getThis()` 是一个虚函数，因此会调用 `Derived::getThis()`。虽然 `Derived::getThis()` 返回一个 ` Derived* `，但由于函数的 `Base` 版本返回的是 ` Base* `，所以返回的 `Derived*` 会被向上转型为 ` Base* `。因为 `Base::printType()` 是非虚函数，所以会调用 `Base::printType()`。

In other words, in the above example, you only get a Derived* if you call getThis() with an object that is typed as a Derived object in the first place.
换句话说，在上述示例中，只有当你最初使用类型为 Derived 的对象调用 getThis()时，才会获得一个 Derived* 。

Note that if printType() were virtual instead of non-virtual, the result of b->getThis() (an object of type Base*) would have undergone virtual function resolution, and Derived::printType() would have been called.
请注意，如果 printType()是虚函数而非非虚函数，那么 b->getThis()的结果（一个类型为 Base* 的对象）将经历虚函数解析过程，并调用 Derived::printType()。

Covariant return types are often used in cases where a virtual member function returns a pointer or reference to the class containing the member function (e.g. Base::getThis() returns a Base*, and Derived::getThis() returns a Derived*). However, this isn’t strictly necessary. Covariant return types can be used in any case where the return type of the override member function is derived from the return type of the base virtual member function.
协变返回类型通常用于虚成员函数返回指向包含该成员函数的类的指针或引用的情况（例如，Base::getThis() 返回 Base* ，而 Derived::getThis() 返回 Derived* ）。但这并非绝对必要。只要重写成员函数的返回类型派生自基类虚成员函数的返回类型，就可以使用协变返回类型。
*/