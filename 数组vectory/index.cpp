#include <iostream>
#include <vector>

template <typename T>
void printArray(const std::vector<T> &arr)
{
    /*
    错误原因详解
依赖名称（Dependent Name）：std::vector<T>::size_type 中的 T 是一个模板参数。在编译器实例化模板之前，它不知道 std::vector<T> 到底是什么类型。
歧义：编译器无法确定 size_type 是 std::vector<T> 的一个静态成员变量还是一个嵌套类型。根据 C++ 标准，默认情况下它会假设这是一个静态成员变量。
解决方案：你需要在 std::vector<T>::size_type 前面加上 typename 关键字，告诉编译器：“请相信我，size_type 是一个类型”。
For advanced readers  面向进阶读者

Any name that depends on a type containing a template parameter is called a dependent name. Dependent names must be prefixed with the keyword typename in order to be used as a type.
任何依赖于包含模板参数的类型名称被称为依赖名称。依赖名称必须加上关键字 typename 前缀才能用作类型。

In the above example, std::vector<T> is a type with a template parameter, so nested type std::vector<T>::size_type is a dependent name, and must be prefixed with typename to be used as a type.
在上面的例子中， std::vector<T> 是一个带有模板参数的类型，因此嵌套类型 std::vector<T>::size_type 是一个依赖名称，必须加上 typename 前缀才能作为类型使用。
    */
    // typename keyword prefix required for dependent type
    for (typename std::vector<T>::size_type index{0}; index < arr.size(); ++index)
        std::cout << arr[index] << ' ';
}

// ... existing code ...

/**
 * @brief 程序入口函数，演示模板化向量打印功能
 *
 * 创建一个包含整数的 std::vector 容器并调用 printArray 函数进行输出展示。
 *
 * @return int 程序退出状态码，返回 0 表示正常退出
 */
int main()
{
    std::vector arr{9, 7, 5, 3, 1};

    printArray(arr);

    return 0;
}
