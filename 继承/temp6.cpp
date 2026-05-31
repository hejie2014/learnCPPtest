#include <iostream>

class Base
{
public:
    void print(int) { std::cout << "Base::print(int)\n"; }
    void print(double) { std::cout << "Base::print(double)\n"; }
};

class Derived : public Base
{
public:
    void print(double) { std::cout << "Derived::print(double)"; } // this function added
};

int main()
{
    Derived d{};
    d.print(5); // calls Derived::print(double), not Base::print(int)

    return 0;
}

/*
For the call d.print(5), the compiler finds one function named print() in Derived, therefore it will only consider functions in Derived when trying to determine what function to resolve to. This function is also the best matching function in Derived for this function call. Therefore, this calls Derived::print(double).
对于调用 d.print(5) ，编译器在 Derived 中找到了一个名为 print() 的函数，因此在尝试确定解析到哪个函数时，它只会考虑 Derived 中的函数。该函数也是 Derived 中对此函数调用的最佳匹配函数。因此，这会调用 Derived::print(double) 。

Since Base::print(int) has a parameter that is a better match for int argument 5 than Derived::print(double), you may have been expecting this function call to resolve to Base::print(int). But because d is a Derived, there is at least one print() function in Derived, and Derived is more derived than Base, the functions in Base are not even considered.
由于 Base::print(int) 的参数比 Derived::print(double) 更匹配 int 参数 5 ，你可能预期此函数调用会解析为 Base::print(int) 。但由于 d 是 Derived ， Derived 中至少存在一个 print() 函数，且 Derived 比 Base 派生程度更高，因此 Base 中的函数根本不会被考虑。
*/

/*
So what if we actually want d.print(5) to resolve to Base::print(int)? One not-great way is to define a Derived::print(int):
那么如果我们真的希望 d.print(5) 解析为 Base::print(int) 呢？一个不太好的方法是定义一个 Derived::print(int) ：
*/
#include <iostream>

class Base
{
public:
    void print(int) { std::cout << "Base::print(int)\n"; }
    void print(double) { std::cout << "Base::print(double)\n"; }
};

class Derived : public Base
{
public:
    void print(int n) { Base::print(n); } // works but not great, as we have to define
    void print(double) { std::cout << "Derived::print(double)"; }
};

int main()
{
    Derived d{};
    d.print(5); // calls Derived::print(int), which calls Base::print(int)

    return 0;
}

/*
While this works, it’s not great, as we have to add a function to Derived for every overload we want to fall through to Base. That could be a lot of extra functions that essentially just route calls to Base.
虽然这种方法可行，但效果并不理想，因为我们需要为每个希望传递到 Base 的重载函数在 Derived 中添加一个对应函数。这可能会产生大量仅用于将调用路由到 Base 的额外函数。

A better option is to use a using-declaration in Derived to make all Base functions with a certain name visible from within Derived:
更好的选择是在 Derived 中使用 using 声明，使 Base 中所有具有特定名称的函数在 Derived 内可见：
*/

#include <iostream>

class Base
{
public:
    void print(int) { std::cout << "Base::print(int)\n"; }
    void print(double) { std::cout << "Base::print(double)\n"; }
};

class Derived : public Base
{
public:
    using Base::print; // make all Base::print() functions eligible for overload resolution
    void print(double) { std::cout << "Derived::print(double)"; }
};

int main()
{
    Derived d{};
    d.print(5); // calls Base::print(int), which is the best matching function visible in Derived

    return 0;
}
/*
By putting the using-declaration using Base::print; inside Derived, we are telling the compiler that all Base functions named print should be visible in Derived, which will cause them to be eligible for overload resolution. As a result, Base::print(int) is selected over Derived::print(double).
通过在 Derived 内部放置 using 声明 using Base::print; ，我们告诉编译器所有名为 print 的 Base 函数应在 Derived 中可见，这将使它们有资格参与重载决议。因此， Base::print(int) 被优先选择，而非 Derived::print(double) 。
*/