#include <iostream>
struct Something
{
    int x;    // no default initialization value (bad)
    int y{};  // value-initialized by default
    int z{2}; // explicit default value
};

int main()
{
    Something s3{}; // value initialize s3.x, use default values for s3.y and s3.z
    std::cout << s3.x << " " << s3.y << " " << s3.z << '\n';
    Something s2; // value initialize s3.x, use default values for s3.y and s3.z
    std::cout << s2.x << " " << s2.y << " " << s2.z << '\n';
    return 0;
}