/*
创建一个存储学生姓名和分数的` struct Student `。创建一个学生数组，并使用` std::max_element `查找分数最高的学生，然后打印该学生的姓名。` std::max_element `接受列表的` begin `和` end `，以及一个接受两个参数并在第一个参数小于第二个参数时返回` true `的函数。
*/

#include <algorithm>
#include <array>
#include <iostream>
#include <string_view>

struct Student
{
    std::string_view name{};
    int points{};
};

int main()
{
    // 这是临时是双括号初始化，而不是花括号初始化
    constexpr std::array<Student, 8> arr{
        {{"Albert", 3},
         {"Ben", 5},
         {"Christine", 2},
         {"Dan", 8},
         {"Enchilada", 4},
         {"Francis", 1},
         {"Greg", 3},
         {"Hagrid", 5}}};

    const auto best{// returns an iterator
                    std::max_element(arr.begin(), arr.end(), [](const auto &a, const auto &b)
                                     { return a.points < b.points; })};

    std::cout << best->name << " is the best student\n"; // must dereference iterator to get element

    return 0;
}

#include <algorithm>
#include <array>
#include <iostream>
#include <string_view>

struct Season
{
    std::string_view name{};
    double averageTemperature{};
};

int main()
{
    std::array<Season, 4> seasons{
        {{"Spring", 285.0},
         {"Summer", 296.0},
         {"Fall", 288.0},
         {"Winter", 263.0}}};

    // We can compare averageTemperature of the two arguments to
    // sort the array.
    // a <b 为true; 10 30 ==>升序
    std::sort(seasons.begin(), seasons.end(),
              [](const auto &a, const auto &b)
              {
                  return a.averageTemperature < b.averageTemperature;
              });

    for (const auto &season : seasons)
    {
        std::cout << season.name << '\n';
    }

    return 0;
}