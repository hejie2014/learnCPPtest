#include <iostream>
#include <vector>

// Function template to calculate the average of the values in a std::vector
// 使用模版
template <typename T>
T calculateAverage(const std::vector<T> &arr)
{
    // 获取数组的大小；以便确定下标
    std::size_t length{arr.size()};
    // 定义平均值
    T average{0};                                       // if our array has elements of type T, our average should have type T too
    for (std::size_t index{0}; index < length; ++index) // iterate through all the elements
        average += arr[index];                          // sum up all the elements
    average /= static_cast<int>(length);                // divide by count of items (integral in nature)

    return average;
}
// 你可能好奇为什么我们将 length 转换为 int 而不是 T 。计算平均值时，我们用总和除以物品数量。物品数量是一个整数值。因此，从语义上讲，除以 int 更为合理。
// calculateAverage() 适用于任何支持函数内部所用运算符（ operator+=(T) 、 operator/=(int) ）的类型 T 。如果尝试使用不支持这些运算符的 T ，编译器在尝试编译实例化的函数模板时会报错。
int main()
{
    std::vector class1{84, 92, 76, 81, 56};
    std::cout << "The class 1 average is: " << calculateAverage(class1) << '\n'; // calc average of 5 ints

    std::vector class2{93.2, 88.6, 64.2, 81.0};
    std::cout << "The class 2 average is: " << calculateAverage(class2) << '\n'; // calc average of 4 doubles

    return 0;
}