#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include <string_view>

enum Pet
{
    cat,   // 0
    dog,   // 1
    pig,   // 2
    whale, // 3
};

constexpr std::string_view getPetName(Pet pet)
{
    switch (pet)
    {
    case cat:
        return "cat";
    case dog:
        return "dog";
    case pig:
        return "pig";
    case whale:
        return "whale";
    default:
        return "???";
    }
}

constexpr std::optional<Pet> getPetFromString(std::string_view sv)
{
    if (sv == "cat")
        return cat;
    if (sv == "dog")
        return dog;
    if (sv == "pig")
        return pig;
    if (sv == "whale")
        return whale;

    return {};
}

// pet is an in/out parameter
// 首先， std::cin 的类型是 std::istream ，因此我们使用 std::istream& 作为左参数和返回值的类型，而不是 std::ostream& 。其次， pet 参数是一个非常量引用。这允许我们的 operator>> 在提取结果匹配时修改传入的右操作数的值。
// 需要修改Pet类型的参数
std::istream &operator>>(std::istream &in, Pet &pet)
{
    std::string s{};
    in >> s; // get input string from user

    std::optional<Pet> match{getPetFromString(s)};
    // 根据用户的输入得到对应的枚举值
    if (match) // if we found a match
    {
        pet = *match; // dereference std::optional to get matching enumerator
        // 赋值，返回输入流
        return in;
    }

    // We didn't find a match, so input must have been invalid
    // so we will set input stream to fail state
    // 这会导致 std::cin 进入失败状态，之后的输入操作将被忽略，直到我们清除错误状态并重置输入流。
    in.setstate(std::ios_base::failbit);

    // On an extraction failure, operator>> zero-initializes fundamental types
    // Uncomment the following line to make this operator do the same thing
    // pet = {};

    return in;
}

int main()
{
    std::cout << "Enter a pet: cat, dog, pig, or whale: ";
    Pet pet{};
    std::cin >> pet;

    if (std::cin) // if we found a match
        std::cout << "You chose: " << getPetName(pet) << '\n';
    else
    {
        // 重置输入流，清除错误状态，并丢弃剩余的输入
        std::cin.clear(); // reset the input stream to good
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Your pet was not valid\n";
    }

    return 0;
}