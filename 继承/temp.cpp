#include <iostream>
#include <string>
#include <string_view>

class Person
{
private:
    std::string m_name;
    int m_age{};

public:
    Person(std::string_view name = "", int age = 0)
        : m_name{name}, m_age{age}
    {
    }

    const std::string &getName() const { return m_name; }
    int getAge() const { return m_age; }
};
// BaseballPlayer publicly inheriting Person
class BaseballPlayer : public Person
{
private:
    double m_battingAverage{};
    int m_homeRuns{};

public:
    BaseballPlayer(std::string_view name = "", int age = 0,
                   double battingAverage = 0.0, int homeRuns = 0)
        : Person{name, age} // call Person(std::string_view, int) to initialize these fields
          ,
          m_battingAverage{battingAverage}, m_homeRuns{homeRuns}
    {
    }

    double getBattingAverage() const { return m_battingAverage; }
    int getHomeRuns() const { return m_homeRuns; }
};
/*
This outputs:  输出结果：

Pedro Cerrano
32
0.342
42
As you can see, the name and age from the base class were properly initialized, as was the number of home runs and batting average from the derived class.
如你所见，基类中的姓名和年龄被正确初始化，派生类中的本垒打数和击球率也同样被正确初始化。
*/