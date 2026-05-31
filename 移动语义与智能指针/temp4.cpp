#include <iostream>
#include <string>
#include <utility> // for std::move
#include <vector>

int main()
{
    std::vector<std::string> v;

    // We use std::string because it is movable (std::string_view is not)
    std::string str{"Knock"};

    std::cout << "Copying str\n";
    // 左值； 调用拷贝构造函数
    v.push_back(str); // calls l-value version of push_back, which copies str into the array element

    std::cout << "str: " << str << '\n';
    std::cout << "vector: " << v[0] << '\n';

    std::cout << "\nMoving str\n";
    // 右值； `std::move` 将左值变量 `str` 转换为右值;调用移动构造函数
    v.push_back(std::move(str)); // calls r-value version of push_back, which moves str into the array element
    // 移动之后，str的内容为 不确定值
    // 对此，C++标准规定：“除非另有说明，被移动后的对象（指 C++标准库中定义的类型）应处于有效但未指定的状态。”
    std::cout << "str: " << str << '\n'; // The result of this is indeterminate
    std::cout << "vector:" << v[0] << ' ' << v[1] << '\n';
    /*
    Copying str
    str: Knock
    vector: Knock
        Moving str
        str:
        vector: Knock Knock

        In the first case, we passed push_back() an l-value, so it used copy semantics to add an element to the vector. For this reason, the value in str is left alone.
在第一种情况下，我们向 push_back()传递了一个左值，因此它使用拷贝语义将元素添加到向量中。因此，str 中的值保持不变。

In the second case, we passed push_back() an r-value (actually an l-value converted via std::move), so it used move semantics to add an element to the vector. This is more efficient, as the vector element can steal the string’s value rather than having to copy it.
在第二种情况下，我们向 push_back()传递了一个右值（实际上是通过 std::move 转换的左值），因此它使用移动语义向向量添加元素。这种方式效率更高，因为向量元素可以直接窃取字符串的值，而无需复制它。
    */
    return 0;
}