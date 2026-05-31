#include <iostream>

int main()
{
    bool b{}; // default initialize to false
    std::cout << "Enter a boolean value: ";
    std::cin >> b;
    std::cout << "You entered: " << b << '\n';
    // 任何其他数值将被解释为 true ，并导致 std::cin 进入故障模式。任何非数值将被解释为 false ，并导致 std::cin 进入故障模式。
    return 0;
}
/*
默认情况下， std::cin 仅接受布尔变量的数值输入： 0 是 false ， 1 是 true 。任何其他数值将被解释为 true ，并导致 std::cin 进入故障模式。任何非数值将被解释为 false ，并导致 std::cin 进入故障模式。
Enter a boolean value: 0
You entered: 0
PS E:\learnCPPtest\数据类型> ./bool
Enter a boolean value: 1
You entered: 1
PS E:\learnCPPtest\数据类型> ./bool
Enter a boolean value: true
You entered: 0
PS E:\learnCPPtest\数据类型> ./bool
Enter a boolean value: 3
You entered: 1

*/