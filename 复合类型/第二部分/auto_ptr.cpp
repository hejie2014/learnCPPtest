#include <string>

std::string *getPtr(); // some function that returns a pointer

int main()
{                              // 当我们使用 auto const 或 const auto 时，实际上是在说“让推导出的指针成为常量指针”。因此在 ptr1 和 ptr2 的情况下，推导出的类型是 std::string* ，然后应用 const，最终类型变为 std::string* const 。这与 const int 和 int const 含义相同的情况类似。
    const auto ptr1{getPtr()}; // std::string* const
    auto const ptr2{getPtr()}; // std::string* const
                               // 然而，当我们使用 auto* 时，const 限定符的顺序至关重要。左侧的 const 表示“使推导出的指针成为指向 const 的指针”，而右侧的 const 则表示“使推导出的指针类型成为 const 指针”。因此， ptr3 最终成为指向 const 的指针，而 ptr4 则成为 const 指针。
    //  与C类似；const修饰的对象；从右往左
    const auto *ptr3{getPtr()}; // const std::string*
    auto *const ptr4{getPtr()}; // std::string* const

    return 0;
}
#include <string>

int main()
{
    std::string s{};
    const std::string *const ptr{&s};
    // ptr1 和 ptr2 的情况很直接。顶层 const（指针本身的 const）会被丢弃，而指向对象的底层 const 则不会被丢弃。因此在这两种情况下，最终类型都是 const std::string* 。
    auto ptr1{ptr};        // const std::string*
    auto *ptr2{ptr};       // const std::string*
                           // ptr3 和 ptr4 的情况也很直接。顶层 const 被移除，但我们又重新应用了它。被指向对象的底层 const 不会被移除。因此在这两种情况下，最终类型都是 const std::string* const 。
                           // 顶层const被丢弃；使用const加回来了
    auto const ptr3{ptr};  // const std::string* const
    const auto ptr4{ptr};  // const std::string* const
                           // 将指针变为const
    auto *const ptr5{ptr}; // const std::string* const
    // data变为const;推到出的类型就是const std::string
    const auto *ptr6{ptr};      // const std::string*
                                // 指针被修饰两次
    const auto const ptr7{ptr}; // error: const qualifer can not be applied twice

    const auto *const ptr8{ptr}; // const std::string* const

    return 0;
}