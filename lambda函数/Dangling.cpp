// 变量在 lambda 定义时被捕获。如果通过引用捕获的变量在 lambda 之前被销毁，那么 lambda 将持有一个悬空引用。

#include <iostream>
#include <string>

// returns a lambda
auto makeWalrus(const std::string &name)
{
    // Capture name by reference and return the lambda.
    return [&]()
    {
        std::cout << "I am a walrus, my name is " << name << '\n'; // Undefined behavior
    };
}

int main()
{
    // Create a new walrus whose name is Roofus.
    // sayName is the lambda returned by makeWalrus.
    auto sayName{makeWalrus("Roofus")};

    // Call the lambda function that makeWalrus returned.
    sayName();

    return 0;
}

/*
The call to makeWalrus() creates a temporary std::string from the string literal "Roofus". The lambda in makeWalrus() captures the temporary string by reference. The temporary string dies at the end of the full expression containing the call to makeWalrus(), but the lambda sayName still references it past that point. Thus, when we call sayName, the dangling reference is accessed, causing undefined behavior.
对 makeWalrus() 的调用会从字符串字面量 "Roofus" 创建一个临时 std::string 。 makeWalrus() 中的 lambda 通过引用捕获了该临时字符串。这个临时字符串在包含 makeWalrus() 调用的完整表达式结束时消亡，但 lambda sayName 在此之后仍引用它。因此，当我们调用 sayName 时，访问了悬空引用，导致未定义行为。

Note that this also happens if "Roofus" is passed to makeWalrus() by value. Parameter name dies at the end of makeWalrus(), and the lambda is left holding a dangling reference.
注意，即使将 "Roofus" 按值传递给 makeWalrus() ，也会发生这种情况。参数 name 在 makeWalrus() 结束时失效，而 lambda 会持有一个悬空引用。

Warning  警告

Be extra careful when you capture variables by reference, especially with a default reference capture. The captured variables must outlive the lambda.
按引用捕获变量时要格外小心，尤其是使用默认引用捕获时。被捕获的变量必须比 lambda 存活得更久。
*/