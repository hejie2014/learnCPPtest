#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

struct StudentGrade
{
    std::string name{}; // 学生的姓名，默认初始化为空字符串 ""
    char grade{};       // 学生的成绩，默认初始化为 '\0' (空字符)
};

class GradeMap
{
private:
    std::vector<StudentGrade> m_map{}; // 注意它的返回值是 char&（字符的引用），这意味着它返回的不是成绩的副本，而是成绩变量本身，因此可以被赋值。

public:
    // std::string_view name: 作为参数，它比传 const std::string& 更高效，因为它不需要分配内存拷贝字符串，只需提供一个查看字符串的“窗口”。
    char &operator[](std::string_view name);
};

char &GradeMap::operator[](std::string_view name)
{ // 1. 查找学生是否已经存在
    auto found{std::find_if(m_map.begin(), m_map.end(),
                            [name](const auto &student) {      // this is a lambda that captures name from the surrounding scope
                                return (student.name == name); // so we can use name here
                            })};
    /*  ○ [name] 叫作捕获列表，它把外部传入的 name 抓取到 Lambda 内部使用。
○ 参数 student 代表 vector 遍历过程中的每一个 StudentGrade 元素。
○ 如果 student.name 等于要找的 name，返回 true，find_if 就会停止搜索并返回指向该元素的迭代器（指针）。*/

    if (found != m_map.end())
    {
        return found->grade;
    }

    // otherwise create a new StudentGrade for this student and add
    // it to the end of our vector.  Then return the grade.

    // emplace_back version (C++20 onward)
    // StudentGrade is an aggregate and emplace_back only works with aggregates as of C++20
    // 3. 如果没找到，则创建新学生记录
    //   return m_map.emplace_back(std::string{name}).grade;
    /*
    ● 如果执行到了这里，说明该学生以前不在列表中。
    ● emplace_back(std::string{name}): 在 vector 的末尾直接构造一个新的 StudentGrade 对象。
      ○ 注：正如代码注释所言，在 C++20 之前，emplace_back 不能直接用于这种聚合（Aggregate）类型的初始化，所以以前只能用 push_back。C++20 放宽了限制。
      ○ StudentGrade 的 name 被设为传入的 name，grade 默认为 \0。
    ● .grade: emplace_back 在 C++17 之后会返回对新插入元素的引用。因此这里直接返回新创建的那个学生的 grade 成员的引用。
    */

    m_map.push_back(StudentGrade{std::string{name}});
    return m_map.back().grade;
    ;
    // push_back version (C++17 or older)
    // m_map.push_back(StudentGrade{std::string{name}});
    // return m_map.back().grade;
}

int main()
{
    GradeMap grades{};

    grades["Joe"] = 'A';
    grades["Frank"] = 'B';

    std::cout << "Joe has a grade of " << grades["Joe"] << '\n';
    std::cout << "Frank has a grade of " << grades["Frank"] << '\n';

    return 0;
}