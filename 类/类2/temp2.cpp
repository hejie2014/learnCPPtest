#include <iostream>

class Something
{
public:
    Something() = default;
    Something(const Something &)
    {
        std::cout << "Copy constructor called\n";
    }
};

Something rvo()
{
    return Something{}; // calls Something() and copy constructor
}

Something nrvo()
{
    Something s{}; // calls Something() //正常的默认构造函数
    return s;      // calls copy constructor
}

int main()
{
    std::cout << "Initializing s1\n";
    Something s1{rvo()}; // calls copy constructor

    std::cout << "Initializing s2\n";
    Something s2{nrvo()}; // calls copy constructor
                          /*在 C++14 或更早版本中，若禁用复制省略，上述程序会调用复制构造函数 4 次
                          Once when rvo returns Something to main.
                          当 rvo 返回 Something 给 main 时。
                          Once when the return value of rvo() is used to initialize s1.
                          当 rvo() 的返回值被用来初始化 s1 时。
                          Once when nrvo returns s to main.
                          当 nrvo 将 s 返回给 main 时。
                          Once when the return value of nrvo() is used to initialize s2.
                          当 nrvo() 的返回值被用来初始化 s2 时。
                          */
    return 0;
}