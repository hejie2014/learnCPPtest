#include <iostream>

void fun(const int &lref) // l-value arguments will select this function
{
    std::cout << "l-value reference to const: " << lref << '\n';
}

void fun(int &&rref) // r-value arguments will select this function
{
    std::cout << "r-value reference: " << rref << '\n';
}

int main()
{
    int x{5};
    fun(x); // l-value argument calls l-value version of function
    fun(5); // r-value argument calls r-value version of function

    return 0;
}
/*
l-value reference to const: 5
r-value reference: 5
As you can see, when passed an l-value, the overloaded function resolved to the version with the l-value reference. When passed an r-value, the overloaded function resolved to the version with the r-value reference (this is considered a better match than an l-value reference to const).
如你所见，当传入左值时，重载函数解析为左值引用版本；当传入右值时，重载函数解析为右值引用版本（这被视为比 const 左值引用更优的匹配）。
*/

// 右值引用变量是左值
int &&ref{5};
fun(ref);
/*
Which version of fun would you expect the above to call: fun(const int&) or fun(int&&)?
你期望上述代码调用哪个版本的 fun ： fun(const int&) 还是 fun(int&&) ？

The answer might surprise you. This calls fun(const int&).
答案可能会让你惊讶。这调用了 fun(const int&) 。

Although variable ref has type int&&, when used in an expression it is an lvalue (as are all named variables). The type of an object and its value category are independent.
尽管变量 ref 的类型是 int&& ，但在表达式中使用时，它是一个左值（所有命名变量都是如此）。对象的类型及其值类别是相互独立的。

You already know that literal 5 is an rvalue of type int, and int x is an lvalue of type int. Similarly, int&& ref is an lvalue of type int&&.
你已经知道字面量 5 是类型为 int 的右值，而 int x 是类型为 int 的左值。类似地， int&& ref 是类型为 int&& 的左值。

So not only does fun(ref) call fun(const int&), it does not even match fun(int&&), as rvalue references can’t bind to lvalues.
因此， fun(ref) 不仅调用了 fun(const int&) ，甚至无法匹配 fun(int&&) ，因为右值引用不能绑定到左值。
*/