#include <vector>
#include <iostream>

namespace Students
{
    enum Names
    {
        kenny,   // 0
        kyle,    // 1
        stan,    // 2
        butters, // 3
        cartman, // 4
        wendy,   // 5 (added)
        // add future enumerators here
        max_students // now 6
    };
}
// 我们在两个地方使用了 max_students ：首先，我们创建了一个长度为 max_students 的 std::vector ，这样向量中每个学生对应一个元素。我们还使用 max_students 来打印学生人数。
// 因为如果以后添加了另一个枚举器（就在 max_students 之前），那么 max_students 会自动增大一个单位，而我们所有使用 max_students 的数组都会自动更新为新的长度，无需额外修改。
int main()
{
    std::vector<int> testScores(Students::max_students); // will now allocate 6 elements

    testScores[Students::stan] = 76; // still works

    std::cout << "The class has " << Students::max_students << " students\n";

    return 0;
}

// 更常见的情况是，我们使用初始化值列表创建数组，并打算用枚举器来索引该数组。在这种情况下，断言容器的大小等于我们的计数枚举器会很有用。如果此断言触发，则要么是我们的枚举器列表有误，要么是我们提供了错误数量的初始化值。当向枚举中添加新枚举器，但未向数组添加新的初始化值时，这种情况很容易发生。
#include <cassert>
#include <iostream>
#include <vector>

enum StudentNames
{
    kenny,       // 0
    kyle,        // 1
    stan,        // 2
    butters,     // 3
    cartman,     // 4
    max_students // 5
};

int main()
{
    std::vector testScores{78, 94, 66, 77, 14};

    // Ensure the number of test scores is the same as the number of students
    assert(std::size(testScores) == max_students);

    return 0;
}