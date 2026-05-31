#include <cassert> // for assert()

// 首先，括号运算符必须作为成员函数实现。其次，在非面向对象的 C++ 中，() 运算符用于调用函数。对于类而言，operator() 只是一个普通的运算符，像其他重载运算符一样调用一个名为 operator() 的函数。
class Matrix
{
private:
    double m_data[4][4]{};

public:
    // 非常量对象调用；返回引用
    double &operator()(int row, int col);
    // 常量对象调用；返回值
    double operator()(int row, int col) const; // for const objects
                                               // 函数对象调用
    void operator()();
};

double &Matrix::operator()(int row, int col)
{
    assert(row >= 0 && row < 4);
    assert(col >= 0 && col < 4);

    return m_data[row][col];
}

double Matrix::operator()(int row, int col) const
{
    assert(row >= 0 && row < 4);
    assert(col >= 0 && col < 4);

    return m_data[row][col];
}
/**
 * @brief 重置矩阵的所有元素为0.0的函数
 *
 * 这个是Matrix类的重载函数调用运算符()的实现，它没有参数，用于将4x4矩阵的所有元素重置为0.0
 */
void Matrix::operator()()
{
    // reset all elements of the matrix to 0.0
    for (int row{0}; row < 4; ++row)
    {
        for (int col{0}; col < 4; ++col)
        {
            m_data[row][col] = 0.0;
        }
    }
}

#include <iostream>

int main()
{
    Matrix matrix;
    // 进行赋值操作
    matrix(1, 2) = 4.5;
    matrix(); // erase matrix
    std::cout << matrix(1, 2) << '\n';

    return 0;
}