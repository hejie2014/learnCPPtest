#include <string>

const std::string &getConstRef(); // some function that returns a const reference
// 去除引用可能会将底层 const 变为顶层 const： const std::string& 是底层 const，但去除引用后得到 const std::string ，这是一个顶层 const。
// 由于 getConstRef() 返回的是 const std::string& ，引用首先被丢弃，剩下 const std::string 。这个 const 现在是顶层 const，因此也被丢弃，最终推导出的类型为 std::string 。
int main()
{
    auto ref1{getConstRef()};       // std::string (reference and top-level const dropped)
    const auto ref2{getConstRef()}; // const std::string (reference dropped, const dropped, const reapplied)
    // 当涉及 ref3 时情况会更有趣。通常引用会被先丢弃，但由于我们重新应用了引用，它就不会被丢弃。这意味着类型仍然是 const std::string& 。而且由于这个 const 是底层 const，它也不会被丢弃。因此推导出的类型是 const std::string& 。
    auto &ref3{getConstRef()}; // const std::string& (reference dropped and reapplied, low-level const not dropped)
    // ref4 的情况与 ref3 类似，只是我们也重新应用了 const 限定符。由于类型已经被推导为 const 引用，我们在这里重新应用 const 是多余的。话虽如此，使用 const 可以明确表明我们的结果将是 const（而在 ref3 的情况下，结果的 const 性质是隐式的，并不明显）。
    const auto &ref4{getConstRef()}; // const std::string& (reference dropped and reapplied, low-level const not dropped)

    return 0;
}