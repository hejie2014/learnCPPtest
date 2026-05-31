#include <array>
#include <iostream>
#include <string>
#include <string_view>

// ============================================================================
// 颜色定义和工具
// ============================================================================
namespace Color
{
    // 枚举定义所有可用的颜色
    enum Type
    {
        black,     // 0
        red,       // 1
        blue,      // 2
        max_colors // 3 —— 技巧：用作计数器，不表示实际颜色
    };

    // 导入 string_view 字面量后缀 sv 的命名空间
    // 这样我们可以用 "black"sv 来创建 string_view 而不是 const char*
    using namespace std::string_view_literals;

    // 编译期常量数组，存储每个颜色对应的名称
    // 数组下标与枚举值一一对应：0→"black", 1→"red", 2→"blue"
    // 使用 "black"sv 而不是 "black"，可以让编译器推导出 std::string_view 类型
    constexpr std::array colorName{"black"sv, "red"sv, "blue"sv};

    // 编译期断言：确保颜色名称的数量与枚举值数量一致
    // 如果以后新增了颜色枚举但忘记添加名称，编译就会失败
    static_assert(std::size(colorName) == max_colors);
}

// ============================================================================
// 工具函数：将枚举值转换为对应的名称字符串
// ============================================================================

/**
 * 根据颜色枚举值获取对应的名称
 *
 * @param color  颜色枚举值
 * @return       对应的 string_view 名称
 *
 * 原理：枚举值（0, 1, 2）天然就是数组下标，
 * 直接用 static_cast 转换为 size_t 后索引 colorName 数组
 */
constexpr std::string_view getColorName(Color::Type color)
{
    return Color::colorName[static_cast<std::size_t>(color)];
}

// ============================================================================
// 运算符重载：让 Color::Type 支持流输入/输出
// ============================================================================

/**
 * 重载 << 运算符：让 Color::Type 可以直接输出到标准输出流
 *
 * @param out  输出流（如 std::cout）
 * @param color  要输出的颜色枚举值
 * @return     输出流的引用（支持链式调用：cout << a << b）
 *
 * 注意：参数和返回值都是引用，避免不必要的拷贝
 *
 * 使用示例：
 *   Color::Type shirt { Color::blue };
 *   std::cout << shirt;  // 输出 "blue"
 */
std::ostream &operator<<(std::ostream &out, Color::Type color)
{
    return out << getColorName(color);
}

/**
 * 重载 >> 运算符：让 Color::Type 可以从输入流中读取
 *
 * @param in    输入流（如 std::cin）
 * @param color 输出参数（非const引用），用于存储解析后的颜色枚举值
 * @return      输入流的引用（支持链式调用，也用于检查输入是否成功）
 *
 * 输入流程：
 * 1. 读取用户输入的一行文本
 * 2. 在 colorName 数组中查找匹配的颜色名称
 * 3. 找到 → 设置对应的枚举值
 * 4. 找不到 → 设置输入流为失败状态
 */
std::istream &operator>>(std::istream &in, Color::Type &color)
{
    std::string input{};

    // ★★★ 重点：读取用户输入（详见下方专门解释）
    std::getline(in >> std::ws, input);

    // ---------- 查找匹配的颜色名称 ----------
    // 遍历 colorName 数组
    for (std::size_t index = 0; index < Color::colorName.size(); ++index)
    {
        if (input == Color::colorName[index])
        {
            // 找到匹配！索引值就是枚举值
            // 例如 index=0 对应 Color::black
            color = static_cast<Color::Type>(index);
            return in; // 成功，返回流
        }
    }

    // ---------- 没有找到匹配 ----------
    // 设置输入流为失败状态（failbit）
    // 这样调用方可以通过 if (!std::cin) 检测到输入无效
    in.setstate(std::ios_base::failbit);

    // 标准库约定：提取失败时，基本类型参数应该被零初始化
    // 下面这行是可选的，取消注释可以遵循这个约定
    // color = {};

    return in;
}

// ============================================================================
// 主程序：演示颜色的输入输出
// ============================================================================
int main()
{
    // 初始化一件蓝色衬衫
    auto shirt{Color::blue};

    // 输出当前颜色 —— 使用了重载的 operator<<
    std::cout << "Your shirt is " << shirt << '\n'; // 输出：Your shirt is blue

    // 让用户输入新颜色
    std::cout << "Enter a new color: ";
    std::cin >> shirt; // 使用了重载的 operator>>

    // 检查输入是否成功
    if (!std::cin)
        std::cout << "Invalid\n"; // 输入了无效颜色名
    else
        std::cout << "Your shirt is now " << shirt << '\n'; // 输入成功

    return 0;
}