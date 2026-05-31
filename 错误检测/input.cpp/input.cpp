#include <iostream>

double getDouble()
{
    std::cout << "Enter a double value: ";
    double d{};
    std::cin >> d;
    return d;
}
char getOperation()
{
    std::cout << "Enter an operation(+,-,*,/): ";
    char op{};
    std::cin >> op;
    return op;
}
void printResult(double x, char operation, double y)
{
    std::cout << x << " " << operation << " " << y << " = ";
    switch (operation)
    {
    case '+':
        std::cout << x + y;
        break;
    case '-':
        std::cout << x - y;
        break;
    case '*':
        std::cout << x * y;
        break;
    case '/':
        std::cout << x / y;
        break;
    }
}

int main()
{
    double x{getDouble()};
    char operation{getOperation()};
    double y{getDouble()};
    printResult(x, operation, y);
    return 0;
}