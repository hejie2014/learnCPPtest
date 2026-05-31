#include <chrono>
#include <random>
#include <iostream>

class Random
{
private: // could be public if we want these to be accessible
    static std::mt19937 generate()
    {
        std::random_device rd{};

        // Create seed_seq with high-res clock and 7 random numbers from std::random_device
        std::seed_seq ss{
            static_cast<std::seed_seq::result_type>(std::chrono::steady_clock::now().time_since_epoch().count()),
            rd(), rd(), rd(), rd(), rd(), rd(), rd()};

        return std::mt19937{ss};
    }

    static inline std::mt19937 mt{generate()}; // generates a seeded std::mt19937 and copies it into our global object

public:
    // Generate a random int between [min, max] (inclusive)
    static int get(int min, int max)
    {
        return std::uniform_int_distribution{min, max}(mt);
    }
};
/*
1.在命名空间中声明的任何对象都是全局变量。当我们在命名空间中声明 inline std::mt19937 mt 时，实际上是将 mt 声明为内联全局变量。这使得整个程序能够通过全局变量 mt 使用 std::mt19937 的单一实例。
2.比之下，当类对象被实例化时，该类对象会包含每个非静态数据成员的副本。我们不希望每个类对象都拥有自己的 std::mt19937 副本。因此，我们声明 static inline std::mt19937 mt ，这告诉编译器 std::mt19937 的单一实例应作为 Random 类的一部分存在。将 mt 定义为 static inline 使其成为内联变量，允许我们在类定义内部对其进行初始化
3.我们还使成员函数 static ，这样无需实例化 Random 对象即可访问它们。
*/
int main()
{
    // Print a bunch of random numbers
    for (int count{1}; count <= 10; ++count)
        std::cout << Random::get(1, 6) << '\t';
    // 5       2       6       1       6       4       1       3       6       2
    std::cout << '\n';

    return 0;
}