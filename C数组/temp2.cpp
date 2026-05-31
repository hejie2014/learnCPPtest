#include <array>
#include <iostream>

// An alias template for a two-dimensional std::array
template <typename T, std::size_t Row, std::size_t Col>
using Array2d = std::array<std::array<T, Col>, Row>;

// Fetch the number of rows from the Row non-type template parameter
template <typename T, std::size_t Row, std::size_t Col>
constexpr int rowLength(const Array2d<T, Row, Col> &) // you can return std::size_t if you prefer
{
    return Row;
}

// Fetch the number of cols from the Col non-type template parameter
template <typename T, std::size_t Row, std::size_t Col>
constexpr int colLength(const Array2d<T, Row, Col> &) // you can return std::size_t if you prefer
{
    return Col;
}

/*
如果任何维度的长度为 0，这可以避免未定义行为，因为它仅使用数组的类型信息，而非数组的实际数据。这也使我们能够轻松地将长度作为 int 返回（无需使用 static_cast，因为从 constexpr std::size_t 转换为 constexpr int 是非窄化转换，因此隐式转换即可）。
*/
int main()
{
    // Define a two-dimensional array of int with 3 rows and 4 columns
    Array2d<int, 3, 4> arr{{{1, 2, 3, 4},
                            {5, 6, 7, 8},
                            {9, 10, 11, 12}}};

    std::cout << "Rows: " << rowLength(arr) << '\n'; // get length of first dimension (rows)
    std::cout << "Cols: " << colLength(arr) << '\n'; // get length of second dimension (cols)

    return 0;
}