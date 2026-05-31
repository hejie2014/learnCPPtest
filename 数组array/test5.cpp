#include <array>
#include <iostream>
#include <string>
#include <string_view>

// ============================================================================
// 动物数据定义
// ============================================================================
namespace Animal
{
    // 枚举所有动物类型
    enum Type
    {
        chicken,    // 0
        dog,        // 1
        cat,        // 2
        elephant,   // 3
        duck,       // 4
        snake,      // 5
        max_animals // 6 —— 用作计数器，不代表实际动物
    };

    // 存储每种动物的属性：名称、腿数、叫声
    struct Data
    {
        std::string_view name{};  // 动物名称
        int legs{};               // 腿的数量
        std::string_view sound{}; // 叫声
    };

    // 包含所有动物类型的编译期数组
    // 用于遍历所有可能的动物
    constexpr std::array types{chicken, dog, cat, elephant, duck, snake};

    // 包含所有动物数据的编译期数组
    // 下标与枚举值一一对应：0→chicken, 1→dog, ...
    constexpr std::array data{
        Data{"chicken", 2, "cluck"},
        Data{"dog", 4, "woof"},
        Data{"cat", 4, "meow"},
        Data{"elephant", 4, "pawoo"},
        Data{"duck", 2, "quack"},
        Data{"snake", 0, "hissss"},
    };

    // 编译期断言：确保 types 数组的大小与 max_animals 一致
    // 如果以后新增了动物但忘记更新 types 数组，编译就会失败
    static_assert(std::size(types) == max_animals);

    // 编译期断言：确保 data 数组的大小与 max_animals 一致
    // 防止数据遗漏或多余
    static_assert(std::size(data) == max_animals);
}

// ============================================================================
// 输入运算符重载：从输入流读取动物名称并转换为枚举值
// ============================================================================

/**
 * 重载 >> 运算符，让用户可以通过名称输入动物类型
 *
 * @param in      输入流（如 std::cin）
 * @param animal  输出参数（非const引用），存储解析出的动物枚举值
 * @return        输入流的引用，用于链式调用和状态检查
 *
 * 工作流程：
 * 1. 跳过前导空白，读取一行文本作为动物名称
 * 2. 在 Animal::data 数组中查找匹配的名称
 * 3. 找到 → 将索引转换为枚举值赋给 animal
 * 4. 未找到 → 设置输入流为失败状态（failbit）
 */
std::istream &operator>>(std::istream &in, Animal::Type &animal)
{
    std::string input{};

    // 读取一行输入
    // std::ws 先跳过所有前导空白（包括之前可能遗留的换行符）
    // getline 读取直到换行符，丢弃换行符
    std::getline(in >> std::ws, input);

    // 遍历所有动物的数据，查找名称匹配
    for (std::size_t index = 0; index < Animal::data.size(); ++index)
    {
        if (input == Animal::data[index].name)
        {
            // 找到匹配：索引值即枚举值
            animal = static_cast<Animal::Type>(index);
            return in; // 成功，返回流
        }
    }

    // 没有找到匹配的名称 → 设置流为失败状态
    // 这样调用方可以通过 if (!std::cin) 检测到输入无效
    in.setstate(std::ios_base::failbit);
    return in;
}

// ============================================================================
// 打印单种动物的信息
// ============================================================================

/**
 * 根据动物枚举类型，打印该动物的详细信息
 *
 * @param type  动物枚举值
 *
 * 直接从 data 数组中根据枚举值索引获取 Data 对象，
 * 然后格式化输出：名称、腿数、叫声
 */
void printAnimalData(Animal::Type type)
{
    // 通过枚举值直接索引 data 数组，获取对应动物的数据
    // 使用引用避免拷贝
    const Animal::Data &animal{Animal::data[type]};

    std::cout << "A " << animal.name << " has " << animal.legs
              << " legs and says " << animal.sound << ".\n";
}

// ============================================================================
// 主程序
// ============================================================================
int main()
{
    // ---------- 用户输入一种动物 ----------
    std::cout << "Enter an animal: ";
    Animal::Type type{}; // 初始化为 0 (chicken)，但会被输入覆盖
    std::cin >> type;    // 使用重载的 operator>> 读取动物名称

    // ---------- 检查输入是否有效 ----------
    if (!std::cin)
    {
        // 输入无效（名称不匹配或流错误）
        std::cin.clear(); // 清除错误标志，恢复流状态
        std::cout << "That animal couldn't be found.\n";

        // 将 type 设置为一个不可能匹配任何实际动物的值
        // 这样后续打印其余动物时，不会错误地跳过某个动物
        type = Animal::max_animals;
    }
    else
    {
        // 输入有效，打印这种动物的信息
        printAnimalData(type);
    }

    // ---------- 打印所有其他动物的信息 ----------
    std::cout << "\nHere is the data for the rest of the animals:\n";

    // 遍历所有动物类型
    for (auto a : Animal::types)
    {
        // 跳过用户输入的那种动物（如果输入有效）
        // 如果 type 被设为 max_animals（无效值），则条件永远为 true，打印全部动物
        if (a != type)
            printAnimalData(a);
    }

    return 0;
}