#include <iostream>
#include <utility>   // For std::pair, std::make_pair, std::move, std::move_if_noexcept
#include <stdexcept> // std::runtime_error

class MoveClass
{
private:
    int *m_resource{};

public:
    MoveClass() = default;

    MoveClass(int resource)
        : m_resource{new int{resource}}
    {
    }

    // Copy constructor
    MoveClass(const MoveClass &that)
    {
        // deep copy
        if (that.m_resource != nullptr)
        {
            m_resource = new int{*that.m_resource};
        }
    }

    // Move constructor
    MoveClass(MoveClass &&that) noexcept
        : m_resource{that.m_resource}
    {
        that.m_resource = nullptr;
    }

    ~MoveClass()
    {
        std::cout << "destroying " << *this << '\n';

        delete m_resource;
    }

    friend std::ostream &operator<<(std::ostream &out, const MoveClass &moveClass)
    {
        out << "MoveClass(";

        if (moveClass.m_resource == nullptr)
        {
            out << "empty";
        }
        else
        {
            out << *moveClass.m_resource;
        }

        out << ')';

        return out;
    }
};

class CopyClass
{
public:
    bool m_throw{};

    CopyClass() = default;

    // Copy constructor throws an exception when copying from
    // a CopyClass object where its m_throw is 'true'
    CopyClass(const CopyClass &that)
        : m_throw{that.m_throw}
    {
        if (m_throw)
        {
            throw std::runtime_error{"abort!"};
        }
    }
};

int main()
{
    // We can make a std::pair without any problems:
    std::pair my_pair{MoveClass{13}, CopyClass{}};

    std::cout << "my_pair.first: " << my_pair.first << '\n';

    // But the problem arises when we try to move that pair into another pair.
    try
    {
        my_pair.second.m_throw = true; // To trigger copy constructor exception

        // The following line will throw an exception
        std::pair moved_pair{std::move(my_pair)}; // We'll comment out this line later
        // std::pair moved_pair{ std::move_if_noexcept(my_pair) }; // We'll uncomment this later

        std::cout << "moved pair exists\n"; // Never prints
    }
    catch (const std::exception &ex)
    {
        std::cerr << "Error found: " << ex.what() << '\n';
    }

    std::cout << "my_pair.first: " << my_pair.first << '\n';

    return 0;
}

/*
destroying MoveClass(empty)
my_pair.first: MoveClass(13)
destroying MoveClass(13)
Error found: abort!
my_pair.first: MoveClass(empty)
destroying MoveClass(empty)

Let’s explore what happened. The first printed line shows the temporary MoveClass object used to initialize my_pair gets destroyed as soon as the my_pair instantiation statement has been executed. It is empty since the MoveClass subobject in my_pair was move constructed from it, demonstrated by the next line which shows my_pair.first contains the MoveClass object with value 13.
让我们来探究发生了什么。第一行输出显示，用于初始化 my_pair 的临时 MoveClass 对象在 my_pair 实例化语句执行完毕后立即被销毁。这是 empty 的，因为 my_pair 中的 MoveClass 子对象是通过移动构造从该临时对象创建的——下一行输出显示 my_pair.first 包含值为 13 的 MoveClass 对象，这证实了这一点。

It gets interesting in the third line. We created moved_pair by copy constructing its CopyClass subobject (it doesn’t have a move constructor), but that copy construction threw an exception since we changed the Boolean flag. Construction of moved_pair was aborted by the exception, and its already-constructed members were destroyed. In this case, the MoveClass member was destroyed, printing destroying MoveClass(13) variable. Next we see the Error found: abort! message printed by main().
有趣的部分出现在第三行。我们通过拷贝构造其 CopyClass 子对象创建了 moved_pair （它没有移动构造函数），但由于我们更改了布尔标志，这次拷贝构造抛出了异常。 moved_pair 的构造因异常而中止，其已构造的成员被销毁。在这种情况下， MoveClass 成员被销毁，打印出 destroying MoveClass(13) variable 。接下来我们看到 main() 打印的 Error found: abort! 消息。

When we try to print my_pair.first again, it shows the MoveClass member is empty. Since moved_pair was initialized with std::move, the MoveClass member (which has a move constructor) got move constructed and my_pair.first was nulled.
当我们再次尝试打印 my_pair.first 时，显示 MoveClass 成员为空。由于 moved_pair 是用 std::move 初始化的， MoveClass 成员（拥有移动构造函数）被移动构造，而 my_pair.first 被置空。

Finally, my_pair was destroyed at the end of main().
最后， my_pair 在 main() 函数结束时被销毁。

To summarize the above results: the move constructor of std::pair used the throwing copy constructor of CopyClass. This copy constructor threw an exception, causing the creation of moved_pair to abort, and my_pair.first to be permanently damaged. The strong exception guarantee was not preserved.
总结上述结果： std::pair 的移动构造函数使用了 CopyClass 的会抛出异常的拷贝构造函数。该拷贝构造函数抛出了异常，导致 moved_pair 的创建中止，且 my_pair.first 被永久损坏。 strong exception guarantee 未能得到保留。
*/

/*

Key insight  关键洞察

std::move_if_noexcept will return a movable r-value if the object has a noexcept move constructor, otherwise it will return a copyable l-value. We can use the noexcept specifier in conjunction with std::move_if_noexcept to use move semantics only when a strong exception guarantee exists (and use copy semantics otherwise).
如果对象具有 noexcept 移动构造函数， std::move_if_noexcept 将返回可移动的右值，否则将返回可复制的左值。我们可以将 noexcept 说明符与 std::move_if_noexcept 结合使用，仅在存在强异常保证时使用移动语义（否则使用复制语义）。

Let’s update the code in the previous example as follows:
让我们将上一个示例中的代码更新如下：

//std::pair moved_pair{std::move(my_pair)}; // comment out this line now
std::pair moved_pair{std::move_if_noexcept(my_pair)}; // and uncomment this line
Running the program again prints:
再次运行程序，输出结果为：

destroying MoveClass(empty)
my_pair.first: MoveClass(13)
destroying MoveClass(13)
Error found: abort!
my_pair.first: MoveClass(13)
destroying MoveClass(13)
As you can see, after the exception was thrown, the subobject my_pair.first still points to the value 13.
如你所见，异常抛出后，子对象 my_pair.first 仍指向值 13 。

The move constructor of std::pair isn’t noexcept (as of C++20), so std::move_if_noexcept returns my_pair as an l-value reference. This causes moved_pair to be created via the copy constructor (rather than the move constructor). The copy constructor can throw safely, because it doesn’t modify the source object.
std::pair 的移动构造函数在 C++20 中并非 noexcept ，因此 std::move_if_noexcept 返回 my_pair 作为左值引用。这导致 moved_pair 通过拷贝构造函数（而非移动构造函数）创建。拷贝构造函数可以安全地抛出异常，因为它不会修改源对象。

The standard library uses std::move_if_noexcept often to optimize for functions that are noexcept. For example, std::vector::resize will use move semantics if the element type has a noexcept move constructor, and copy semantics otherwise. This means std::vector will generally operate faster with objects that have a noexcept move constructor.
标准库经常使用 std::move_if_noexcept 来优化那些 noexcept 的函数。例如，如果元素类型具有 noexcept 移动构造函数， std::vector::resize 将使用移动语义，否则使用复制语义。这意味着 std::vector 通常对具有 noexcept 移动构造函数的对象操作更快。
*/