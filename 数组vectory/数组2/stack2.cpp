#include <iostream>
#include <vector>

void printStack(const std::vector<int> &stack)
{
    if (stack.empty()) // if stack.size == 0
        std::cout << "Empty";

    for (auto element : stack)
        std::cout << element << ' ';

    // \t is a tab character, to help align the text
    std::cout << "\tCapacity: " << stack.capacity() << "  Length " << stack.size() << "\n";
}

int main()
{ // reserve() 成员函数可用于重新分配 std::vector 而不改变当前长度。
    std::vector<int> stack{};

    printStack(stack);

    stack.reserve(6); // reserve space for 6 elements (but do not change length)
    printStack(stack);

    stack.push_back(1);
    printStack(stack);

    stack.push_back(2);
    printStack(stack);

    stack.push_back(3);
    printStack(stack);

    std::cout << "Top: " << stack.back() << '\n';

    stack.pop_back();
    printStack(stack);

    stack.pop_back();
    printStack(stack);

    stack.pop_back();
    printStack(stack);

    return 0;
}
/*
Empty   Capacity: 0  Length 0
Empty   Capacity: 6  Length 0
1       Capacity: 6  Length 1
1 2     Capacity: 6  Length 2
1 2 3   Capacity: 6  Length 3
Top: 3
1 2     Capacity: 6  Length 2
1       Capacity: 6  Length 1
Empty   Capacity: 6  Length 0
*/