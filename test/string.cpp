#include <iostream>
#include <string>

int main()
{
    std::cout << "Pick 1 or 2: ";
    int choice{};
    std::cin >> choice;

    std::cout << "Now enter your name: ";
    std::string name{};
    std::getline(std::cin, name); // note: no std::ws here
    // std::getline(std::cin >> std::ws, name); // note: no std::ws here
    std::cout << '\n'
              << name << 123;
    //  std::cout << "Hello, " << name << ", you picked " << choice << '\n';
    /*
    问题出在输入缓冲区的换行符残留。当你输入 2 然后按回车时，输入流中实际是 "2\n"。std::cin >> choice 会读取整数 2，但不会读取后面的换行符 \n，于是它仍然留在缓冲区里。
    紧接着执行 std::getline(std::cin, name)，它的读取规则是：直到遇到换行符为止（换行符会被丢弃，但不存入字符串）。由于缓冲区里第一个字符就是残留的 \n，std::getline 立刻读到一个空行，name 便成了空字符串，程序直接跳到下一行输出。
    最终效果就是：
    */
    return 0;
}