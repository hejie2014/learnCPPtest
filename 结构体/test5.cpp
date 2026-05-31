#include <iostream>
#include <utility>

// CTAD 代表类模板实参推导，而非类模板形参推导，因此它仅能推导模板实参的类型，而非模板形参的类型。
// CTAD 不能用于函数参数中。
// void print(std::pair p) // compile error, CTAD can't be used here
// {
//     std::cout << p.first << ' ' << p.second << '\n';
// }
template <typename T, typename U>
void print(std::pair<T, U> p)
{
    std::cout << p.first << ' ' << p.second << '\n';
}
int main()
{
    std::pair p{1, 2}; // p deduced to std::pair<int, int>  推断std::pair<int, int>
    print(p);

    return 0;
}