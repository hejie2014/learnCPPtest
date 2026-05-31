/*
创建一个名为 Shape 的抽象类。该类应包含三个函数：一个接受并返回 std::ostream& 的纯虚打印函数、一个重载的 operator<< 以及一个空的虚析构函数。
*/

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
/*
从 Shape 派生两个类：Triangle 和 Circle。Triangle 应有 3 个 Point 作为成员。Circle 应有一个中心 Point 和一个整数半径。重写 print() 函数，使以下程序能够运行：
*/

#include <iostream>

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
};

int main()
{
    Circle c{Point{1, 2}, 7};
    std::cout << c << '\n';

    Triangle t{Point{1, 2}, Point{3, 4}, Point{5, 6}};
    std::cout << t << '\n';

    return 0;
}

/*
给定上述类（Point、Shape、Circle 和 Triangle），完成以下程序：
#include <vector>
#include <iostream>

int main()
{
    std::vector<Shape*> v{
      new Circle{Point{ 1, 2 }, 7},
      new Triangle{Point{ 1, 2 }, Point{ 3, 4 }, Point{ 5, 6 }},
      new Circle{Point{ 7, 8 }, 3}
    };

    // print each shape in vector v on its own line here

    std::cout << "The largest radius is: " << getLargestRadius(v) << '\n'; // write this function

    // delete each element in the vector here

    return 0;
}
The program should print the following:
程序应输出以下内容：

Circle(Point(1, 2), radius 7)
Triangle(Point(1, 2), Point(3, 4), Point(5, 6))
Circle(Point(7, 8), radius 3)
The largest radius is: 7
*/

#include <iostream>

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
};

// h/t to reader Olivier for this updated solution
// assumes radiuses are >= 0
// 传入一个动态数组，元素是指向Shape对象的指针
int getLargestRadius(const std::vector<Shape *> &v)
{
    int largestRadius{0};

    // Loop through all the shapes in the vector
    // 遍历向量中的所有形状
    for (const auto *element : v)
    {
        // // Ensure the dynamic cast succeeds by checking for a null pointer result
        // 确保动态转换成功，检查空指针结果
        if (auto *c{dynamic_cast<const Circle *>(element)})
        {
            // 如果成功，将largestRadius更新为当前圆的半径和largestRadius中的较大值
            largestRadius = std::max(largestRadius, c->getRadius());
        }
    }

    return largestRadius;
}
int main()
{
    std::vector<Shape *> v{
        new Circle{Point{1, 2}, 7},
        new Triangle{Point{1, 2}, Point{3, 4}, Point{5, 6}},
        new Circle{Point{7, 8}, 3}};
    // 打印向量中的每个形状
    for (const auto *element : v) // element will be a Shape*
        std::cout << *element << '\n';

    std::cout << "The largest radius is: " << getLargestRadius(v) << '\n';

    // 释放指针指向的内存
    for (const auto *element : v)
        delete element;

    return 0;
}

/*
附加题：更新之前的解决方案以使用 std::vector<std::unique_ptr<Shape>> 。请记住 std::unique_ptr 不可复制。

h/t to reader surrealcereal for this idea.
感谢读者 surrealcereal 提供此想法。


Hint: You can’t initialize the vector using a std::initializer_list, since this requires elements to be copied.
提示：你不能使用 std::initializer_list 来初始化 vector，因为这需要复制元素。

Hint: std::unique_ptr::get() returns a pointer to the managed element.
提示：std::unique_ptr::get() 返回指向被管理元素的指针。
*/
