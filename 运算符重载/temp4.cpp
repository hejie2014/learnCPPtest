#include <iostream>

class Point
{
private:
    double m_x{};
    double m_y{};
    double m_z{};

public:
    Point(double x = 0.0, double y = 0.0, double z = 0.0)
        : m_x{x}, m_y{y}, m_z{z}
    {
    }

    friend std::ostream &operator<<(std::ostream &out, const Point &point);
};

std::ostream &operator<<(std::ostream &out, const Point &point)
{
    // Since operator<< is a friend of the Point class, we can access Point's members directly.
    out << "Point(" << point.m_x << ", " << point.m_y << ", " << point.m_z << ')'; // actual output done here

    return out; // return std::ostream so we can chain calls to operator<<
}
/*
这里最棘手的部分是返回类型。对于算术运算符，我们通过值计算并返回单个结果（因为我们在创建并返回一个新结果）。然而，如果尝试通过值返回 std::ostream ，将会遇到编译器错误。这是因为 std::ostream 明确禁止复制操作。
*/
int main()
{
    const Point point1{2.0, 3.0, 4.0};

    std::cout << point1 << '\n';

    return 0;
}

/*
It is also possible to overload the input operator. This is done in a manner analogous to overloading the output operator. The key thing you need to know is that std::cin is an object of type std::istream. Here’s our Point class with an overloaded operator>> added:
也可以重载输入运算符。其实现方式与重载输出运算符类似。需要了解的关键点是 std::cin 是 std::istream 类型的对象。以下是添加了重载 operator>> 的 Point 类：
*/

#include <iostream>

class Point
{
private:
    double m_x{};
    double m_y{};
    double m_z{};

public:
    Point(double x = 0.0, double y = 0.0, double z = 0.0)
        : m_x{x}, m_y{y}, m_z{z}
    {
    }

    friend std::ostream &operator<<(std::ostream &out, const Point &point);
    friend std::istream &operator>>(std::istream &out, Point &point);
};

std::ostream &operator<<(std::ostream &out, const Point &point)
{
    // Since operator<< is a friend of the Point class, we can access Point's members directly.
    out << "Point(" << point.m_x << ", " << point.m_y << ", " << point.m_z << ')';

    return out;
}

// note that point must be non-const so we can modify the object
std::istream &operator>>(std::istream &in, Point &point)
{
    // This version subject to partial extraction issues (see below)
    in >> point.m_x >> point.m_y >> point.m_z;

    return in;
}

int main()
{
    std::cout << "Enter a point: ";

    Point point{1.0, 2.0, 3.0}; // non-zero test data
    std::cin >> point;

    std::cout << "You entered: " << point << '\n';

    return 0;
}
/*
让我们将重载的 Point operator>> 重新实现为事务性操作：
*/
// note that point must be non-const so we can modify the object
// note that this implementation is a non-friend
std::istream &operator>>(std::istream &in, Point &point)
{
    double x{};
    double y{};
    double z{};

    if (in >> x >> y >> z)      // if all extractions succeeded
        point = Point{x, y, z}; // overwrite our existing point

    return in;
}
/*
In this implementation, we’re not overwriting the data members directly with the user’s input. Instead, we’re extracting the user’s input to temporary variables (x, y, and z). Once all extraction attempts have completed, we check whether all extractions were successful. If so, then we update all the members of Point together. Otherwise, we do not update any of them.
在此实现中，我们不会直接用用户输入覆盖数据成员。而是先将用户输入提取到临时变量（ x 、 y 和 z ）中。当所有提取操作完成后，我们检查是否所有提取都成功。如果成功，则同时更新 Point 的所有成员；否则，不更新任何成员。
*/

// note that point must be non-const so we can modify the object
// note that this implementation is a non-friend
/*
虽然上述 operator>> 可以防止部分提取，但这与 operator>> 对基本类型的处理方式不一致。当对基本类型对象的提取失败时，该对象并非保持不变——而是会被复制赋值为 0 （这确保了即使对象在提取尝试前未被初始化，也能拥有某个一致的值）。因此，为保持一致性，你可能希望失败的提取能将对象重置为默认状态（至少在该状态存在的情况下）。
*/
std::istream &operator>>(std::istream &in, Point &point)
{
    double x{};
    double y{};
    double z{};

    in >> x >> y >> z;
    // 提取成功进行更新； 否则则将 point 重置为默认状态
    point = in ? Point{x, y, z} : Point{};

    return in;
}

/*
当 operator>> 无法提取任何内容到变量时， std::cin 会自动进入失败模式（我们将在第 9.5 课——std::cin 与处理无效输入中讨论）。该函数的调用者随后可以检查 std::cin 以判断是否失败，并相应处理这种情况。

But what about cases where the user inputs a value that is extractable but semantically invalid (e.g. a Fraction with a denominator of 0)? Because std::cin did extract something, it won’t go into failure mode automatically. And then the caller probably won’t realize something went wrong.
但如果用户输入的值是可提取但语义无效的（例如分母为 0 的 Fraction ）呢？由于 std::cin 确实提取了内容，它不会自动进入失败模式。这样一来，调用者可能无法意识到出现了问题。

To address this, we can have our overloaded operator>> determine whether any of the values that were extracted are semantically invalid, and if so, manually put the input stream in failure mode. This can be done by calling std::cin.setstate(std::ios_base::failbit);.
为了解决这个问题，我们可以让重载的 operator>> 判断提取的值在语义上是否无效，如果是，则手动将输入流置于失败模式。这可以通过调用 std::cin.setstate(std::ios_base::failbit); 来实现。

Here’s an example of a transactional overloaded operator>> for Point that will cause the input stream to enter failure mode if the user inputs an extractable negative value:
以下是一个事务性重载 operator>> 的示例，用于 Point ，如果用户输入一个可提取的负值，该重载将导致输入流进入失败模式：

*/
std::istream &operator>>(std::istream &in, Point &point)
{
    double x{};
    double y{};
    double z{};

    in >> x >> y >> z;
    if (x < 0.0 || y < 0.0 || z < 0.0)       // if any extractable input is negative
        in.setstate(std::ios_base::failbit); // set failure mode manually
    point = in ? Point{x, y, z} : Point{};

    return in;
}