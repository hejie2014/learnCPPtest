/*
2d) Extra credit: Update the prior solution to use a std::vector<std::unique_ptr<Shape>>. Remember that std::unique_ptr is not copyable.
2d) 附加题：更新之前的解决方案以使用 std::vector<std::unique_ptr<Shape>> 。请记住 std::unique_ptr 不可复制。

h/t to reader surrealcereal for this idea.
感谢读者 surrealcereal 提供此想法。


Hint: You can’t initialize the vector using a std::initializer_list, since this requires elements to be copied.
提示：你不能使用 std::initializer_list 来初始化 vector，因为这需要复制元素。

Hint: std::unique_ptr::get() returns a pointer to the managed element.
提示：std::unique_ptr::get() 返回指向被管理元素的指针。
*/

#include <vector>
#include <iostream>
#include <algorithm> // for std::max
#include <memory>

/**
 * @brief 点类，用于表示二维平面上的一个点
 */
class Point
{
private:
    int m_x{}; // x坐标，使用{}初始化为0
    int m_y{}; // y坐标，使用{}初始化为0

public:
    /**
     * @brief 构造函数，用于创建Point对象
     * @param x 点的x坐标
     * @param y 点的y坐标
     */
    Point(int x, int y)
        : m_x{x}, m_y{y} // 使用成员初始化列表初始化x和y坐标
    {
    }
    // 重载<<运算符，用于输出Point对象的坐标
    friend std::ostream &operator<<(std::ostream &out, const Point &p)
    {
        return out << "Point(" << p.m_x << ", " << p.m_y << ')';
    }
};

class Shape
{
public:
    // 一个接受并返回 std::ostream& 的纯虚打印函数
    virtual std::ostream &print(std::ostream &out) const = 0;
    // 一个重载的 operator<<
    friend std::ostream &operator<<(std::ostream &out, const Shape &p)
    {
        // 调用纯虚函数;并返回ostream&
        return p.print(out);
    }
    // 一个空的虚析构函数
    virtual ~Shape() = default;
};

/**
 * @brief Triangle类，继承自Shape类，表示一个三角形
 */
class Triangle : public Shape
{
private:
    Point m_p1; // 三角形的第一个顶点
    Point m_p2; // 三角形的第二个顶点
    Point m_p3; // 三角形的第三个顶点

public:
    // 构造函数，用于创建Triangle对象
    Triangle(const Point &p1, const Point &p2, const Point &p3)
        : m_p1{p1}, m_p2{p2}, m_p3{p3}
    {
    }
    // 重载<<运算符，用于输出Triangle对象的顶点坐标
    std::ostream &print(std::ostream &out) const override
    {
        // 打印Point对象的坐标
        return out << "Triangle(" << m_p1 << ", " << m_p2 << ", " << m_p3 << ')';
    }
};

/**
 * @brief Circle类，继承自Shape类，表示圆形
 *
 * Circle类是Shape类的一个派生类，用于表示圆形，包含圆心和半径属性。
 */
class Circle : public Shape
{
private:
    Point m_center; // 圆心坐标，使用Point类型表示
    int m_radius;   // 圆的半径，使用整型表示
public:
    // 构造函数，用于创建Circle对象
    Circle(const Point &center, int radius)
        : m_center{center}, m_radius{radius}
    {
    }
    // 重载<<运算符，用于输出Circle对象的圆心和半径
    std::ostream &print(std::ostream &out) const override
    {
        return out << "Circle(" << m_center << ", radius " << m_radius << ')';
    }

    int getRadius() const { return m_radius; } // 获取圆的半径
};

// h/t to reader Olivier for this updated solution
// assumes radiuses are >= 0
// 传入一个动态数组，元素是指向Shape对象的指针
int getLargestRadius(const std::vector<std::unique_ptr<Shape>> &v)
{
    int largestRadius{0};

    // Loop through all the shapes in the vector
    // 遍历向量中的所有形状
    // auto推导出element的类型为std::unique_ptr<Shape>；丢弃了引用以及顶层const(修饰自己)
    for (const auto &element : v)
    {
        // // Ensure the dynamic cast succeeds by checking for a null pointer result
        // 确保动态转换成功，检查空指针结果
        // element.get()) 获取指向被管理元素的指针
        if (auto *c{dynamic_cast<const Circle *>(element.get())})
        {
            // 如果成功，将largestRadius更新为当前圆的半径和largestRadius中的较大值
            largestRadius = std::max(largestRadius, c->getRadius());
        }
    }

    return largestRadius;
}
/**
 * 主函数，演示使用Shape类及其派生类的示例
 * 创建了一个包含不同形状的vector，并计算最大半径
 * @return 程序的退出状态
 */
int main()
{
    // 创建一个存储Shape智能指针的vector
    std::vector<std::unique_ptr<Shape>> v;
    // 预留3个元素的空间以提高性能
    v.reserve(3);
    // 向vector中添加一个圆形，圆心为(1,2)，半径为7
    v.push_back(std::make_unique<Circle>(Point{1, 2}, 7));
    // 向vector中添加一个三角形，三个顶点分别为(1,2), (3,4), (5,6)
    v.push_back(std::make_unique<Triangle>(Point{1, 2}, Point{3, 4}, Point{5, 6}));
    // 向vector中添加一个圆形，圆心为(7,8)，半径为3
    v.push_back(std::make_unique<Circle>(Point{7, 8}, 3));

    // 遍历vector并打印每个形状的信息
    for (const auto &element : v)
        std::cout << *element << '\n';

    // 计算并打印所有形状中的最大半径
    std::cout << "The largest radius is: " << getLargestRadius(v) << '\n';
}