#include <algorithm>
#include <array>
#include <iostream>
#include <string_view>

int main()
{
    constexpr std::array months{// pre-C++17 use std::array<const char*, 12>
                                "January",
                                "February",
                                "March",
                                "April",
                                "May",
                                "June",
                                "July",
                                "August",
                                "September",
                                "October",
                                "November",
                                "December"};

    // Search for two consecutive months that start with the same letter.
    const auto sameLetter{std::adjacent_find(months.begin(), months.end(),
                                             [](const auto &a, const auto &b)
                                             {
                                                 return a[0] == b[0];
                                             })};

    // Make sure that two months were found.
    if (sameLetter != months.end())
    {
        // std::next returns the next iterator after sameLetter
        std::cout << *sameLetter << " and " << *std::next(sameLetter)
                  << " start with the same letter\n";
    }
    // June and July start with the same letter
    return 0;
}
/*
在上面的例子中，我们使用 auto 参数通过 const 引用来捕获字符串。由于所有字符串类型都允许通过 operator[] 访问其单个字符，我们无需关心用户传入的是 std::string 、C 风格字符串还是其他类型。这使得我们可以编写一个能接受任意这些类型的 lambda 表达式，意味着如果后续更改了 months 的类型，我们无需重写该 lambda。
*/

// 然而， auto 并不总是最佳选择。考虑以下情况

#include <algorithm>
#include <array>
#include <iostream>
#include <string_view>

int main()
{
    constexpr std::array months{// pre-C++17 use std::array<const char*, 12>
                                "January",
                                "February",
                                "March",
                                "April",
                                "May",
                                "June",
                                "July",
                                "August",
                                "September",
                                "October",
                                "November",
                                "December"};

    // Count how many months consist of 5 letters
    const auto fiveLetterMonths{std::count_if(months.begin(), months.end(),
                                              [](std::string_view str)
                                              {
                                                  return str.length() == 5;
                                              })};

    std::cout << "There are " << fiveLetterMonths << " months with 5 letters\n";

    return 0;
}
/*
In this example, using auto would infer a type of const char*. C-style strings aren’t easy to work with (apart from using operator[]). In this case, we prefer to explicitly define the parameter as a std::string_view, which allows us to work with the underlying data much more easily (e.g. we can ask the string view for its length, even if the user passed in a C-style array).
在这个例子中，使用 auto 会推断出 const char* 类型。C 风格字符串（除了使用 operator[] 外）并不容易处理。在这种情况下，我们更倾向于将参数显式定义为 std::string_view ，这样可以更轻松地处理底层数据（例如，即使传入的是 C 风格数组，我们也能通过字符串视图获取其长度）。
*/