#include <vector>
#include <iostream>
#include <algorithm> // 用于 std::max
#include <memory>    // 用于 std::unique_ptr 和 std::make_unique

// ==================== Point 类 ====================
/**
 * @brief 点类，表示二维平面上的一个点
 */
class Point
{
private:
    int m_x{}; // x坐标，使用 {} 初始化为 0（防止未初始化）
    int m_y{}; // y坐标，使用 {} 初始化为 0

public:
    /**
     * @brief 构造函数，用于创建 Point 对象
     * @param x 点的x坐标
     * @param y 点的y坐标
     */
    Point(int x, int y)
        : m_x{x}, m_y{y} // 成员初始化列表：直接初始化成员变量
    {
    }

    /**
     * @brief 重载 << 运算符，使 Point 对象可以直接输出到流
     * @param out 输出流对象（如 std::cout）
     * @param p 要输出的 Point 对象
     * @return 返回输出流对象，以便支持链式操作
     */
    friend std::ostream &operator<<(std::ostream &out, const Point &p)
    {
        // 输出格式：Point(x, y)
        return out << "Point(" << p.m_x << ", " << p.m_y << ')';
    }
};

// ==================== Shape 抽象基类 ====================
/**
 * @brief 形状抽象基类，定义了所有形状必须实现的接口
 *
 * 该类通过纯虚函数 print() 强制派生类提供打印功能，
 * 并利用友元函数 operator<< 实现多态输出。
 */
class Shape
{
public:
    /**
     * @brief 纯虚函数，派生类必须重写以实现各自的打印逻辑
     * @param out 输出流对象
     * @return 返回输出流对象
     */
    virtual std::ostream &print(std::ostream &out) const = 0;

    /**
     * @brief 重载 << 运算符，支持多态输出
     *
     * 因为运算符重载不能是虚函数，所以通过调用虚函数 print() 来实现
     * 多态行为。无论通过基类引用/指针指向何种派生类对象，
     * 都会调用正确的 print() 版本。
     */
    friend std::ostream &operator<<(std::ostream &out, const Shape &p)
    {
        // 调用纯虚函数，实现多态打印
        return p.print(out);
    }

    /**
     * @brief 虚析构函数
     *
     * 确保通过基类指针删除派生类对象时，派生类的析构函数能被正确调用。
     * 使用 = default 让编译器自动生成实现。
     */
    virtual ~Shape() = default;
};

// ==================== Triangle 类 ====================
/**
 * @brief Triangle 类，继承自 Shape，表示一个三角形
 *
 * 包含三个顶点坐标。
 */
class Triangle : public Shape
{
private:
    Point m_p1; // 第一个顶点
    Point m_p2; // 第二个顶点
    Point m_p3; // 第三个顶点

public:
    /**
     * @brief 构造函数，使用三个 Point 对象初始化三角形
     * @param p1 第一个顶点
     * @param p2 第二个顶点
     * @param p3 第三个顶点
     */
    Triangle(const Point &p1, const Point &p2, const Point &p3)
        : m_p1{p1}, m_p2{p2}, m_p3{p3}
    {
    }

    /**
     * @brief 重写基类的纯虚函数 print()
     * @param out 输出流对象
     * @return 返回输出流对象
     * @note override 关键字让编译器检查是否真正重写了基类虚函数
     */
    std::ostream &print(std::ostream &out) const override
    {
        // 输出格式：Triangle(顶点1, 顶点2, 顶点3)
        // 由于 Point 也重载了 <<，因此可以直接输出
        return out << "Triangle(" << m_p1 << ", " << m_p2 << ", " << m_p3 << ')';
    }
};

// ==================== Circle 类 ====================
/**
 * @brief Circle 类，继承自 Shape，表示圆形
 *
 * 包含圆心坐标和半径。
 */
class Circle : public Shape
{
private:
    Point m_center; // 圆心坐标
    int m_radius;   // 半径

public:
    /**
     * @brief 构造函数，初始化圆心和半径
     * @param center 圆心坐标
     * @param radius 半径
     */
    Circle(const Point &center, int radius)
        : m_center{center}, m_radius{radius}
    {
    }

    /**
     * @brief 重写基类的 print()，打印圆的信息
     */
    std::ostream &print(std::ostream &out) const override
    {
        // 输出格式：Circle(圆心, radius 半径值)
        return out << "Circle(" << m_center << ", radius " << m_radius << ')';
    }

    /**
     * @brief 获取圆的半径
     * @return 半径值
     */
    int getRadius() const { return m_radius; }
};

// ==================== 工具函数 ====================
/**
 * @brief 计算一个形状容器中所有圆形的最大半径
 *
 * 使用 dynamic_cast 在运行时判断 Shape 指针实际指向的是否为 Circle 对象。
 * 如果转换成功，说明是圆形，则比较并更新最大半径。
 * 假设所有半径均 >= 0。
 *
 * @param v 由 unique_ptr<Shape> 组成的向量，每个元素独占管理一个形状对象
 * @return 容器中圆形的最大半径，如果没有圆形则返回 0
 */
int getLargestRadius(const std::vector<std::unique_ptr<Shape>> &v)
{
    int largestRadius{0}; // 记录当前最大半径

    // 遍历向量中的每一个形状（const auto & 避免拷贝 unique_ptr）
    for (const auto &element : v)
    {
        // dynamic_cast 尝试将基类指针转换为 Circle 指针
        // element.get() 获取 unique_ptr 管理的裸指针
        // 如果转换失败（即不是 Circle），dynamic_cast 返回 nullptr
        auto *c{dynamic_cast<const Circle *>(element.get())};

        // 判断转换是否成功（c 不为空）
        if (c)
        {
            // 使用 std::max 更新最大半径
            largestRadius = std::max(largestRadius, c->getRadius());
        }
    }

    return largestRadius;
}

// ==================== 主函数 ====================
/**
 * @brief 程序入口，演示多态、智能指针以及 dynamic_cast 的使用
 */
int main()
{
    // 创建一个存储 Shape 智能指针的 vector
    // unique_ptr 保证每个形状对象被唯一管理，离开作用域时自动释放
    std::vector<std::unique_ptr<Shape>> v;

    // 预留足够容量，避免后续 push_back 时的重新分配
    v.reserve(3);

    // 向容器中插入不同形状
    // std::make_unique<Circle>(...) 创建 Circle 对象并返回其 unique_ptr
    v.push_back(std::make_unique<Circle>(Point{1, 2}, 7));                          // 圆形，半径 7
    v.push_back(std::make_unique<Triangle>(Point{1, 2}, Point{3, 4}, Point{5, 6})); // 三角形
    v.push_back(std::make_unique<Circle>(Point{7, 8}, 3));                          // 圆形，半径 3

    // 遍历容器并输出每个形状
    // 由于 Shape 重载了 operator<< 且 print() 为虚函数，此处会多态输出对应的信息
    for (const auto &element : v)
        std::cout << *element << '\n'; // *element 解引用 unique_ptr，得到 Shape&

    // 输出所有圆形中的最大半径
    std::cout << "The largest radius is: " << getLargestRadius(v) << '\n';

    // 程序结束，v 离开作用域，所有 unique_ptr 自动销毁，释放对象内存
    return 0;
}