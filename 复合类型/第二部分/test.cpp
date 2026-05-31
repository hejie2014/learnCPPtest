#include <iostream>
#include <cstddef> // for std::nullptr_t

void print(std::nullptr_t)
{
    std::cout << "in print(std::nullptr_t)\n";
}

void print(int *)
{
    std::cout << "in print(int*)\n";
}
/*
In the above example, the function call print(nullptr) resolves to the function print(std::nullptr_t) over print(int*) because it doesn’t require a conversion.
在上面的例子中，函数调用 print(nullptr) 解析为函数 print(std::nullptr_t) 而非 print(int*) ，因为它不需要进行类型转换。

The one case that might be a little confusing is when we call print(ptr) when ptr is holding the value nullptr. Remember that function overloading matches on types, not values, and ptr has type int*. Therefore, print(int*) will be matched. print(std::nullptr_t) isn’t even in consideration in this case, as pointer types will not implicitly convert to a std::nullptr_t.
一个可能让人有点困惑的情况是，当 ptr 持有值 nullptr 时调用 print(ptr) 。请记住，函数重载匹配的是类型而非值，而 ptr 的类型是 int* 。因此，会匹配到 print(int*) 。在这种情况下， print(std::nullptr_t) 根本不在考虑范围内，因为指针类型不会隐式转换为 std::nullptr_t 。
*/
int main()
{
    print(nullptr); // calls print(std::nullptr_t)

    int x{5};
    int *ptr{&x};

    print(ptr); // calls print(int*)

    ptr = nullptr;
    print(ptr); // calls print(int*) (since ptr has type int*)

    return 0;
}