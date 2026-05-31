#ifndef SIGNED_ARRAY_VIEW_H
#define SIGNED_ARRAY_VIEW_H

#include <cstddef> // 引入 std::size_t（无符号整数类型）和 std::ptrdiff_t（有符号整数类型）

/**
 * SignedArrayView - 有符号索引的数组视图
 *
 * 设计目的：
 * 标准库容器（如 std::vector）的 size() 和 operator[] 都使用无符号类型（size_t），
 * 这会导致以下常见问题：
 * 1. 倒序遍历时，index >= 0 永远为真（因为无符号类型不会小于0），造成死循环
 * 2. 混合有符号/无符号运算时可能发生隐式类型转换，产生意外行为
 *
 * SignedArrayView 通过包装原始容器，提供使用有符号类型（ptrdiff_t）的索引接口，
 * 让开发者可以安全地使用有符号索引来访问容器元素，避免上述陷阱。
 *
 * @tparam T  容器类型（如 std::vector<int>、std::array<int, 5> 等）
 *            要求：必须支持 operator[] 和 size() 方法，
 *                  且必须有 size_type 成员类型
 */
template <typename T>
class SignedArrayView // 需要 C++17 或更高版本（使用了类模板参数推导等特性）
{
private:
    // 持有原始容器的引用，而非拷贝
    // 这样做的好处：
    // 1. 零开销：不复制数据，只是一个引用（相当于指针）
    // 2. 实时同步：对视图的修改会直接影响原始容器
    T &m_array;

public:
    /**
     * Index 类型别名
     *
     * 使用 std::ptrdiff_t 作为索引类型，它是有符号整数
     * - 在 64 位系统上通常是 long long（8 字节）
     * - 能够表示负数，适合倒序遍历
     * - 是 C++ 标准中用于表示指针差值的类型，足够容纳容器大小的差值
     */
    using Index = std::ptrdiff_t;

    /**
     * 构造函数
     *
     * 接收一个容器的引用，创建该容器的有符号视图
     *
     * @param array  原始容器的引用（左值引用，不能绑定到临时对象）
     *
     * 使用示例：
     *   std::vector<int> vec{1, 2, 3};
     *   SignedArrayView view{vec};  // view 现在可以安全地使用有符号索引访问 vec
     */
    SignedArrayView(T &array)
        : m_array{array} {} // 使用成员初始化列表初始化引用成员

    /**
     * operator[] - 非const版本（可读写）
     *
     * 允许通过有符号索引来访问并修改容器元素。
     * 内部将有符号索引 static_cast 为容器的无符号 size_type，
     * 然后调用原始容器的 operator[]。
     *
     * @param index  有符号索引值（可以为负数，但负数会导致未定义行为）
     * @return       返回容器中对应元素的非const引用，因此可以修改该元素
     *
     * 调用场景：当 SignedArrayView 对象本身是非const时调用此版本
     * 示例：
     *   SignedArrayView view{vec};
     *   view[0] = 42;  // ✅ 可以修改元素，调用此版本
     *
     * 注意：使用 static_cast 进行类型转换，不会进行边界检查
     */
    constexpr auto &operator[](Index index)
    {
        // 将 signed 索引转换为容器要求的 unsigned 索引
        // static_cast 是显式类型转换，比 C 风格转换更安全
        return m_array[static_cast<typename T::size_type>(index)];
    }

    /**
     * operator[] - const版本（只读）
     *
     * 允许通过有符号索引来读取容器元素，但不允许修改。
     * 函数末尾的 const 限定符表示此函数不会修改 SignedArrayView 对象本身。
     *
     * @param index  有符号索引值
     * @return       返回容器中对应元素的const引用，因此不能通过它修改元素
     *
     * 调用场景：
     * 1. SignedArrayView 对象本身是 const 时
     * 2. 通过 const 引用或指针调用时
     * 示例：
     *   const SignedArrayView view{vec};
     *   std::cout << view[0];  // ✅ 可以读取
     *   view[0] = 42;          // ❌ 编译错误！返回的是 const 引用，不能修改
     *
     * 为什么需要两个重载版本？
     * 这是 C++ 中 const 正确性的体现：
     * - 非const对象调用非const版本，获得可修改的引用
     * - const对象调用const版本，获得只读的引用，防止意外修改
     * - 编译器根据对象的const属性自动选择，无歧义
     */
    constexpr const auto &operator[](Index index) const
    {
        return m_array[static_cast<typename T::size_type>(index)];
    }

    /**
     * ssize() - 返回容器大小的有符号版本
     *
     * 标准库的 size() 返回无符号的 size_t，这里将其转换为有符号的 Index。
     * 方法名 ssize 取自 C++20 标准库中的 std::ssize()，表示 "signed size"。
     *
     * @return  容器中元素的数量，以有符号整数类型返回
     *
     * 使用示例：
     *   SignedArrayView view{vec};
     *   // 安全地从最后一个元素遍历到第一个
     *   for (auto i = view.ssize() - 1; i >= 0; --i) {
     *       std::cout << view[i] << ' ';
     *   }
     *   // 如果用 vec.size() - 1，当 vec 为空时 size() - 1 会溢出成巨大正数
     *
     * 注意：static_cast 是安全的，因为容器的大小不可能超过 ptrdiff_t 的最大值
     * （如果有容器能容纳超过 ptrdiff_t 最大值的元素，那它本身就有问题）
     */
    constexpr auto ssize() const
    {
        // 将 size_t（无符号）转换为 ptrdiff_t（有符号）
        return static_cast<Index>(m_array.size());
    }
};

#endif // SIGNED_ARRAY_VIEW_H
//
#include <iostream>
#include <vector>
#include "SignedArrayView.h"

int main()
{
    // C++17 的类模板参数推导（CTAD）
    // 编译器从初始化列表 {9, 7, 5, 3, 1} 自动推导出类型为 std::vector<int>
    std::vector arr{9, 7, 5, 3, 1};

    // 创建一个有符号索引视图
    // sarr 持有 arr 的引用，后续对 sarr 的操作实际上是操作 arr
    // 注意：这里也使用了 CTAD，编译器推导出 T 为 std::vector<int>
    SignedArrayView sarr{arr};

    // 演示：使用有符号索引安全地倒序遍历
    // sarr.ssize() 返回有符号整数 5
    // 循环：index 从 4 递减到 0
    // 如果用 arr.size() - 1，由于 arr.size() 返回无符号的 size_t
    //   当 index 减到 -1 时，比较 index >= 0 会进行无符号比较
    //   size_t 的 -1 实际上是极大值（4294967295），循环不会停止
    //   使用 sarr.ssize() 后，index 是有符号的 ptrdiff_t
    //   当 index 变为 -1 时，-1 >= 0 为 false，循环正确退出
    for (auto index{sarr.ssize() - 1}; index >= 0; --index)
        std::cout << sarr[index] << ' '; // 输出：1 3 5 7 9

    // 输出换行
    std::cout << '\n';

    // 其他可能的用法演示：

    // 1. 修改元素（调用非const版本的 operator[]）
    sarr[0] = 10; // 将 arr[0] 改为 10

    // 2. const 视图只能读取不能修改
    const auto &csarr = sarr; // csarr 是 SignedArrayView 的 const 引用
    std::cout << csarr[0];    // ✅ 可以读取（调用const版本的 operator[]）
    // csarr[0] = 20;          // ❌ 编译错误！返回的是 const 引用

    // 3. 正向遍历同样更安全
    for (Index i = 0; i < sarr.ssize(); ++i)
    {
        // 使用有符号索引，避免混合符号类型的警告
        std::cout << sarr[i] << ' ';
    }

    return 0;
}