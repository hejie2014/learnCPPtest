#include <iostream>
#include <sstream> // for std::stringstream
#include <string>

int main(int argc, char *argv[])
{
    if (argc <= 1)
    {
        // On some operating systems, argv[0] can end up as an empty string instead of the program's name.
        // We'll conditionalize our response on whether argv[0] is empty or not.
        if (argv[0])
            std::cout << "Usage: " << argv[0] << " <number>" << '\n';
        else
            std::cout << "Usage: <program name> <number>" << '\n';

        return 1;
    }

    std::stringstream convert{argv[1]}; // set up a stringstream variable named convert, initialized with the input from argv[1]

    int myint{};
    if (!(convert >> myint)) // do the conversion
        myint = 0;           // if conversion fails, set myint to a default value

    std::cout << "Got integer: " << myint << '\n';

    return 0;
}
// std::stringstream` 的工作方式与 `std::cin` 非常相似。在此例中，我们使用 `argv[1]` 的值对其进行初始化，以便通过 `operator>>` 将值提取到整型变量中（这与使用 `std::cin` 的方式相同）。