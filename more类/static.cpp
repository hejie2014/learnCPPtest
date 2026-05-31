#include <iostream>

class IDGenerator
{
private:
    static inline int s_nextID{1};

public:
    static int getNextID(); // Here's the declaration for a static function
};

// Here's the definition of the static function outside of the class.  Note we don't use the static keyword here.
// 不在需要static关键字
int IDGenerator::getNextID() { return s_nextID++; }
/*
类与头文件所述，在类定义内部定义的成员函数是隐式内联的。在类定义外部定义的成员函数并非隐式内联，但可通过使用 inline 关键字使其成为内联函数。因此，在头文件中定义的静态成员函数应设为 inline ，以避免当该头文件被包含到多个翻译单元时违反单一定义规则（ODR）。
*/
int main()
{
    for (int count{0}; count < 5; ++count)
        std::cout << "The next ID is: " << IDGenerator::getNextID() << '\n';

    return 0;
}