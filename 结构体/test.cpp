#include <iostream>

struct Rectangle
{
    double length{};
    double width{};
};
std::ostream &operator<<(std::ostream &out, const Rectangle &e)
{
    out << "length: " << e.length << " width: " << e.width;
    return out;
}
int main()
{
    const Rectangle unit{1.0, 1.0};
    const Rectangle zero{}; // value-initialize all members
    std::cout << unit << '\n';
    std::cout << zero << '\n';
    /*
    length: 1 width: 1
    length: 0 width: 0
    */
    return 0;
}