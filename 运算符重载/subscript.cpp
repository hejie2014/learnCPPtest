#include <iostream>

class IntList
{
private:
    int m_list[10]{};

public:
    /*
    main() 中的 array 本身是 int[10]，没有退化
    传递给构造函数时发生了退化，形参接收到的是 int*
    构造函数通过指针+偏移量 array[0]~array[9] 读取了正确的值
    你的代码能正常运行，但存在越界风险（如果传入长度不足的数组）
    */
    IntList(int *array) : m_list{array[0], array[1], array[2], array[3], array[4], array[5], array[6], array[7], array[8], array[9]} {}
    int &operator[](int index)
    {
        return m_list[index];
    }
};

/*
// Can also be implemented outside the class definition
int& IntList::operator[] (int index)
{
    return m_list[index];
}
*/

int main()
{
    int array[10]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    IntList list{array};
    list[2] = 3;                  // set a value
    std::cout << list[2] << '\n'; // get a value

    return 0;
}