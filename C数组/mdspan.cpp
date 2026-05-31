#include <array>
#include <iostream>
#include <functional>

// ===================================================================
// 1. 别名模板：将一维 std::array 映射为逻辑上的二维数组
// ===================================================================
// 功能：ArrayFlat2d<T, Row, Col> 等价于 std::array<T, Row * Col>
// 即连续存储 Row 行、Col 列的所有元素，行优先排列。
// 例如 ArrayFlat2d<int, 3, 4> 就是一个包含 12 个 int 的 std::array。
template <typename T, std::size_t Row, std::size_t Col>
using ArrayFlat2d = std::array<T, Row * Col>;

// ===================================================================
// 2. 二维视图类：在不复制数据的情况下，以二维方式访问 ArrayFlat2d
// ===================================================================
template <typename T, std::size_t Row, std::size_t Col>
class ArrayView2d
{
private:
    // ---------------------------------------------------------------
    // 为什么使用 std::reference_wrapper 而不是 T& 引用？
    // ---------------------------------------------------------------
    // 如果直接使用 ArrayFlat2d<T,Row,Col>&，则该引用在构造后永远
    // 指向同一个对象，且无法重新绑定。更重要的是，含有引用成员
    // 的类会**自动删除拷贝赋值运算符**（无法改变引用的指向）。
    // std::reference_wrapper 可以像引用一样使用，但允许重新绑定，
    // 且不会导致拷贝赋值被删除，因此视图本身可以整体赋值。
    // 注意：视图所绑定的原数组必须比视图的生命周期更长！
    std::reference_wrapper<ArrayFlat2d<T, Row, Col>> m_arr{};

public:
    // 构造函数：接收一维数组的引用，保存到 m_arr 中
    ArrayView2d(ArrayFlat2d<T, Row, Col> &arr)
        : m_arr{arr}
    {
    }

    // ---------------------------------------------------------------
    // 一维下标访问（operator[]）
    // ---------------------------------------------------------------
    // 直接返回底层一维数组的第 i 个元素（按行优先顺序）
    T &operator[](int i)
    {
        return m_arr.get()[static_cast<std::size_t>(i)];
    }
    const T &operator[](int i) const
    {
        return m_arr.get()[static_cast<std::size_t>(i)];
    }

    // ---------------------------------------------------------------
    // 二维下标访问（operator()）
    // ---------------------------------------------------------------
    // 由于 C++ 在 C++23 之前不支持 operator[] 接收多个参数，
    // 这里使用 operator() 来模拟二维访问：arrView(row, col)
    // 索引换算公式：索引 = row * 列数 + col （行优先）
    T &operator()(int row, int col)
    {
        return m_arr.get()[static_cast<std::size_t>(row * cols() + col)];
    }
    const T &operator()(int row, int col) const
    {
        return m_arr.get()[static_cast<std::size_t>(row * cols() + col)];
    }

    // ---------------------------------------------------------------
    // 如果使用 C++23，可以直接使用多维 operator[]，写法更自然：
    // T& operator[](int row, int col) { ... }
    // const T& operator[](int row, int col) const { ... }
    // （下面的注释代码展示了 C++23 的写法）
    // ---------------------------------------------------------------

    // 返回行数（编译期常量，转为 int 方便与 int 下标配合）
    int rows() const { return static_cast<int>(Row); }
    // 返回列数
    int cols() const { return static_cast<int>(Col); }
    // 返回元素总数
    int length() const { return static_cast<int>(Row * Col); }
};

// ===================================================================
// 3. 使用示例
// ===================================================================
int main()
{
    // 创建一个一维数组，逻辑上为 3 行 4 列的二维矩阵
    // 初始化列表按行优先顺序给出，共 12 个元素：
    // 第0行: 1, 2, 3, 4
    // 第1行: 5, 6, 7, 8
    // 第2行: 9,10,11,12
    ArrayFlat2d<int, 3, 4> arr{
        1, 2, 3, 4,
        5, 6, 7, 8,
        9, 10, 11, 12};

    // 为 arr 创建一个二维视图，arrView 不拥有数据，只是 arr 的窗口
    ArrayView2d<int, 3, 4> arrView{arr};

    // 输出维度信息
    std::cout << "Rows: " << arrView.rows() << '\n'; // 3
    std::cout << "Cols: " << arrView.cols() << '\n'; // 4

    // 以一维方式打印所有元素（按底层存储顺序）
    for (int i = 0; i < arrView.length(); ++i)
        std::cout << arrView[i] << ' ';
    std::cout << '\n';

    // 以二维方式打印，保留行列结构
    for (int row = 0; row < arrView.rows(); ++row)
    {
        for (int col = 0; col < arrView.cols(); ++col)
            std::cout << arrView(row, col) << ' ';
        std::cout << '\n';
    }
    std::cout << '\n';

    return 0;
}
/*
关键设计要点总结：

设计点	说明
ArrayFlat2d	用 std::array 实现扁平化二维存储，避免指针和动态分配。
ArrayView2d	视图模式，不拥有数据，不拷贝原数组，节省内存。
std::reference_wrapper	提供可拷贝赋值的引用语义，解决原生引用无法重新绑定和导致类不可赋值的问题。
operator() 做二维访问	在 C++20 及之前，只能用 operator() 模拟多维下标；C++23 起可直接用 operator[]。
静态类型安全	行列数在编译期确定，所有越界错误可被 std::array 的 at() 或断言捕获（当前代码使用 []，可自行替换）。
行优先索引公式	row * Col + col 确保与初始化列表顺序一致。
*/
#include <array>
#include <iostream>
#include <mdspan>

// 别名模板：将一维std::array映射为二维结构（Row行 x Col列）
template <typename T, std::size_t Row, std::size_t Col>
using ArrayFlat2d = std::array<T, Row * Col>;

int main()
{
    // 定义一个包含12个元素的一维数组（3行4列的扁平化存储）
    ArrayFlat2d<int, 3, 4> arr{
        1, 2, 3, 4,
        5, 6, 7, 8,
        9, 10, 11, 12};

    // 创建指向一维数组的二维视图mdspan
    // 通过data()获取底层数据指针，并指定维度为3x4
    std::mdspan mdView{arr.data(), 3, 4};

    // 获取并输出数组的维度信息（extent表示各维度的大小）
    std::size_t rows{mdView.extents().extent(0)};
    std::size_t cols{mdView.extents().extent(1)};
    std::cout << "Rows: " << rows << '\n';
    std::cout << "Cols: " << cols << '\n';

    // 以一维方式遍历并输出所有元素
    // data_handle()返回底层数据指针，通过线性索引访问
    for (std::size_t i = 0; i < mdView.size(); ++i)
        std::cout << mdView.data_handle()[i] << ' ';
    std::cout << '\n';

    // 以二维方式遍历并输出数组元素
    // 使用多维下标操作符[row, col]直接访问二维视图中的元素
    for (std::size_t row = 0; row < rows; ++row)
    {
        for (std::size_t col = 0; col < cols; ++col)
            std::cout << mdView[row, col] << ' ';
        std::cout << '\n';
    }
    std::cout << '\n';

    return 0;
}