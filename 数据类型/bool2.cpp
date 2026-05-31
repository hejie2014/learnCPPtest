#include <iostream>

int main()
{
    bool b{};
    std::cout << "Enter a boolean value: ";

    // Allow the user to input 'true' or 'false' for boolean values
    // This is case-sensitive, so True or TRUE will not work
    std::cin >> std::boolalpha;
    std::cin >> b;
    // 然而，当 std::boolalpha 用于输入时，将不再接受数值（它们将评估为 false 并导致 std::cin 进入失败模式）。
    // 启用 std::boolalpha 输入将仅允许接受小写 false 或 true 。大写字母的变体将不被接受。 0 和 1 也将不再被接受。
    // Let's also output bool values as `true` or `false`
    std::cout << std::boolalpha;
    std::cout << "You entered: " << b << '\n';
    /*
    请注意，我们使用 std::cin >> std::boolalpha; 输入布尔值作为 true 或 false ，使用 std::cout << std::boolalpha; 输出布尔值作为 true 或 false 。这些是独立的控制，可以分别开启（使用 std::boolalpha ）或关闭（使用 std::noboolalpha ）。
    */
    return 0;
}
/*
Enter a boolean value: true
You entered: true
PS E:\learnCPPtest\数据类型> ./bool2
Enter a boolean value: flase
You entered: false
PS E:\learnCPPtest\数据类型> ./bool2
Enter a boolean value: 1
You entered: false
PS E:\learnCPPtest\数据类型> ./bool2
Enter a boolean value: TRUE
You entered: false

*/