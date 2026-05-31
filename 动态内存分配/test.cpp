#include <algorithm> // std::sort
#include <cstddef>
#include <iostream>
#include <string>

// 需要存储的名字数量
std::size_t getNameCount()
{
    std::cout << "How many names would you like to enter? ";
    std::size_t length{};
    std::cin >> length;

    return length;
}

// 传入一个数组，元素是string类型；以及数组长度；注意退化为指针
// Asks user to enter all the names
void getNames(std::string *names, std::size_t length)
{
    for (std::size_t i{0}; i < length; ++i)
    {
        std::cout << "Enter name #" << i + 1 << ": ";
        // 获取用户输入
        std::getline(std::cin >> std::ws, names[i]);
    }
}

// Prints the sorted names
// 输出排序后的名字
void printNames(std::string *names, std::size_t length)
{
    std::cout << "\nHere is your sorted list:\n";

    for (std::size_t i{0}; i < length; ++i)
        std::cout << "Name #" << i + 1 << ": " << names[i] << '\n';
}

int main()
{
    // length的类型为std::size_t
    std::size_t length{getNameCount()};

    // Allocate an array to hold the names
    // 为名字分配一个数组
    auto *names{new std::string[length]{}};

    getNames(names, length);

    // Sort the array
    // 排序数组
    std::sort(names, names + length);

    printNames(names, length);

    // don't forget to use array delete
    // 释放内存
    delete[] names;
    // we don't need to set names to nullptr/0 here because it's going to go out
    // of scope immediately after this anyway.

    return 0;
}