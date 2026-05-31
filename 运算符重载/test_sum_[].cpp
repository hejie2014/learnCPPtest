/*
A map is a class that stores elements as a key-value pair. The key must be unique, and is used to access the associated pair. In this quiz, we’re going to write an application that lets us assign grades to students by name, using a simple map class. The student’s name will be the key, and the grade (as a char) will be the value.
映射是一种将元素存储为键值对的类。键必须唯一，用于访问关联的对。在本小测验中，我们将编写一个应用程序，通过简单的映射类按姓名为学生分配成绩。学生姓名作为键，成绩（以字符形式）作为值。

a) First, write a struct named StudentGrade that contains the student’s name (as a std::string) and grade (as a char).
a) 首先，编写一个名为 StudentGrade 的结构体，其中包含学生的姓名（作为 std::string ）和成绩（作为 char ）。

*/
#include <string>

struct StudentGrade
{
    std::string name{};
    char grade{};
};
// 添加一个名为 GradeMap 的类，其中包含一个名为 m_map 的 StudentGrade 的 std::vector 。
#include <string>
#include <vector>

struct StudentGrade
{
    std::string name{};
    char grade{};
};

class GradeMap
{
private:
    std::vector<StudentGrade> m_map{};
};
/*
为此类编写一个重载的 operator[] 。该函数应接受一个 std::string 参数，并返回一个 char 类型的引用。在函数体中，首先检查该学生的姓名是否已存在（可使用中的 std::find_if ）。如果学生存在，则返回该成绩的引用并结束。否则，使用 std::vector::emplace_back() 或 std::vector::push_back() 函数为新学生添加一个 StudentGrade 。执行此操作时， std::vector 会将 StudentGrade 的副本添加到自身（必要时会调整大小，并使所有先前返回的引用失效）。最后，我们需要返回刚添加到 std::vector 中的学生成绩的引用。可以通过 std::vector::back() 函数访问刚添加的学生。
*/
#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

struct StudentGrade
{
    std::string name{};
    char grade{};
};

class GradeMap
{
private:
    std::vector<StudentGrade> m_map{};

public:
    char &operator[](std::string_view name);
};

char &GradeMap::operator[](std::string_view name)
{
    auto found{std::find_if(m_map.begin(), m_map.end(),
                            [name](const auto &student) {      // this is a lambda that captures name from the surrounding scope
                                return (student.name == name); // so we can use name here
                            })};

    if (found != m_map.end())
    {
        return found->grade;
    }

    // otherwise create a new StudentGrade for this student and add
    // it to the end of our vector.  Then return the grade.

    // emplace_back version (C++20 onward)
    // StudentGrade is an aggregate and emplace_back only works with aggregates as of C++20
    return m_map.emplace_back(std::string{name}).grade;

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
#include <iostream>
#include <map> // std::map
#include <string>

int main()
{
    // std::map can be initialized
    std::map<std::string, char> grades{
        {"Joe", 'A'},
        {"Frank", 'B'}};

    // and assigned
    grades["Susan"] = 'C';
    grades["Tom"] = 'D';

    std::cout << "Joe has a grade of " << grades["Joe"] << '\n';
    std::cout << "Frank has a grade of " << grades["Frank"] << '\n';

    return 0;
}