#include <functional> // std::reference_wrapper
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

/**
 * @brief 教师类，表示一个教师对象
 */
class Teacher
{
private:
    std::string m_name{}; // 教师姓名

public:
    /**
     * @brief 构造函数，初始化教师姓名
     * @param name 教师姓名
     */
    Teacher(std::string_view name)
        : m_name{name}
    {
    }

    /**
     * @brief 获取教师姓名
     * @return 教师姓名的常量引用
     */
    const std::string &getName() const { return m_name; }
};

/**
 * @brief 系/部门类，包含多个教师
 */
class Department
{
private:
    std::vector<std::reference_wrapper<const Teacher>> m_teachers{}; // 教师列表，使用引用包装器存储教师引用

public:
    Department() = default; // 默认构造函数

    /**
     * @brief 添加教师到部门
     * @param teacher 要添加的教师对象
     */
    void add(const Teacher &teacher)
    {
        m_teachers.emplace_back(teacher);
    }

    friend std::ostream &operator<<(std::ostream &out, const Department &department)
    {
        out << "Department: ";

        for (const auto &teacher : department.m_teachers)
        {
            // teacher类型是std::reference_wrapper<const Teacher>
            // teacher.get() 获取引用包装器中的实际对象
            // 在在实际的对象上调用getName()方法
            out << teacher.get().getName() << ' ';
        }

        out << '\n';

        return out;
    }
};

int main()
{

    Teacher t1{"Bob"};
    Teacher t2{"Frank"};
    Teacher t3{"Beth"};

    {

        Department department{}; // create an empty Department

        department.add(t1);
        department.add(t2);
        department.add(t3);

        std::cout << department;
    }

    std::cout << t1.getName() << " still exists!\n";
    std::cout << t2.getName() << " still exists!\n";
    std::cout << t3.getName() << " still exists!\n";

    return 0;
}