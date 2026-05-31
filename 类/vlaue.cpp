#include <iostream>
#include <string>
#include <string_view>

class Employee
{
    std::string m_name{};

public:
    void setName(std::string_view name) { m_name = name; }
    const std::string &getName() const { return m_name; } //  getter returns by const reference
};

// createEmployee() returns an Employee by value (which means the returned value is an rvalue)
Employee createEmployee(std::string_view name)
{
    Employee e;
    e.setName(name);
    return e;
}

int main()
{
    // 当调用 createEmployee() 时，它会按值返回一个 Employee 对象。这个返回的 Employee 对象是一个右值，其生命周期将持续到包含 createEmployee() 调用的完整表达式结束。当该右值对象被销毁时，任何指向该对象成员的引用都将成为悬垂引用。
    // Case 1: okay: use returned reference to member of rvalue class object in same expression
    // 在情况 1 中，我们调用 createEmployee("Frank") ，它返回一个右值 Employee 对象。接着我们在该右值对象上调用 getName() ，返回对 m_name 的引用。该引用随后立即被用于将名称打印到控制台。此时，包含 createEmployee("Frank") 调用的完整表达式结束，右值对象及其成员被销毁。由于此后不再使用该右值对象或其成员，这种情况是安全的。
    std::cout << createEmployee("Frank").getName();
    // 在情况 2 中，我们遇到了问题。首先， createEmployee("Garbo") 返回一个右值对象。接着我们调用 getName() 来获取该右值中 m_name 成员的引用。这个 m_name 成员随后被用来初始化 ref 。此时，包含 createEmployee("Garbo") 调用的完整表达式结束，右值对象及其成员被销毁，导致 ref 悬空。因此，当我们在后续语句中使用 ref 时，实际上是在访问一个悬空引用，从而产生未定义行为。
    // Case 2: bad: save returned reference to member of rvalue class object for use later
    const std::string &ref{createEmployee("Garbo").getName()}; // reference becomes dangling when return value of createEmployee() is destroyed
    std::cout << ref;                                          // undefined behavior

    // Case 3: okay: copy referenced value to local variable for use later
    // 在情况 3 中，我们使用返回的引用来初始化非引用局部变量 val 。这会导致被引用的成员被复制到 val 中。初始化完成后， val 独立于该引用存在。因此，当右值对象随后被销毁时， val 不会受到此影响。这样 val 就可以在后续语句中安全地输出。
    std::string val{createEmployee("Hans").getName()}; // makes copy of referenced member
    std::cout << val;                                  // okay: val is independent of referenced member

    return 0;
}