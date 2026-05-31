#include <iostream>

int add(int x, int y)
{
    std::cerr << "add() called (x=" << x << ", y=" << y << ")\n";
    return x + y;
}

void printResult(int z)
{
    std::cerr << "printResult() called (z=" << z << ")\n";
    std::cout << "The answer is: " << z << '\n';
}

int getUserInput()
{
    std::cerr << "getUserInput() called\n";
    std::cout << "Enter a number: ";
    int x{};
    std::cin >> x;
    return --x;
}

int main()
{
    std::cerr << "main() called\n";
    int x{getUserInput()};
    std::cerr << "main::x = " << x << '\n';
    int y{getUserInput()};
    std::cerr << "main::y = " << y << '\n';

    int z{add(x, y)};
    std::cerr << "main::z = " << z << '\n';
    printResult(z);

    return 0;
}

/*
main() called
getUserInput() called
Enter a number: 4
main::x = 3
getUserInput() called
Enter a number: 3
main::y = 2
add() called (x=3, y=2)
main::z = 5
printResult() called (z=5)
The answer is: 5

*/