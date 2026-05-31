// Copy init
std::vector<int> v1 = 10; // 10 not an initializer list, copy init won't match explicit constructor: compilation error
// 在情况 v1 中， 10 的初始化值并非初始化列表，因此列表构造函数不匹配。单参数构造函数 explicit std::vector<T>(std::size_t) 也不匹配，因为拷贝初始化不会匹配显式构造函数。由于没有构造函数匹配，这将导致编译错误。

// 在 v2 的情况下， 10 的初始化值并非初始化列表，因此列表构造函数不匹配。单参数构造函数 explicit std::vector<T>(std::size_t) 是匹配的，因此选择了单参数构造函数。
//  Direct init
std::vector<int> v2(10); // 10 not an initializer list, matches explicit single-argument constructor

// 在情况 v3 （列表初始化）中， { 10 } 可以与列表构造函数或 explicit std::vector<T>(std::size_t) 匹配。列表构造函数优先于其他匹配的构造函数，因此被选中。
//  List init
std::vector<int> v3{10}; // { 10 } interpreted as initializer list, matches list constructor

// 在情况 v4 （拷贝列表初始化）中， { 10 } 可以与列表构造函数（这是一个非显式构造函数，因此可用于拷贝初始化）匹配。最终选择了列表构造函数。

// Case v5 surprisingly is an alternate syntax for copy list initialization (not direct initialization), and is the same as v4.
// 情况 v5 令人惊讶地是复制列表初始化（而非直接初始化）的另一种语法形式，与 v4 相同。
//  Copy list init
std::vector<int> v4 = {10}; // { 10 } interpreted as initializer list, matches list constructor
std::vector<int> v5({10});  // { 10 } interpreted as initializer list, matches list constructor

// v6 and v7 are both initialized using empty initializer lists. In this case, the default constructor takes precedence.
// v6 和 v7 都使用空初始化列表进行初始化。在这种情况下，默认构造函数优先。
//  Default init
std::vector<int> v6{};    // {} is empty initializer list, matches default constructor
std::vector<int> v7 = {}; // {} is empty initializer list, matches default constructor
                          // 当 std::vector 作为类类型的成员时，如何提供将 std::vector 长度设置为某个初始值的默认初始化器并不明确
/*
#include <vector>
struct Foo
{
    std::vector<int> v1(8); // compile error: direct initialization not allowed for member default initializers
};
This doesn’t work because direct (parenthesis) initialization is disallowed for member default initializers.
这行不通，因为成员默认初始化器中不允许使用直接（括号）初始化。

When providing a default initializer for a member of a class type:
为类类型的成员提供默认初始化器时：

We must use either copy initialization or list initialization (direct or copy).
我们必须使用拷贝初始化或列表初始化（直接或拷贝形式）。
CTAD is not allowed (so we must explicitly specify the element type).
不允许使用 CTAD（因此必须显式指定元素类型）。
The answer is as follows:
答案如下：

struct Foo
{
    std::vector<int> v{ std::vector<int>(8) }; // ok
};
This creates a std::vector with a capacity of 8, and then uses that as the initializer for v.
这会创建一个容量为 8 的 std::vector ，然后将其用作 v 的初始化器。
*/

/*
这是 C++初始化中的一个痛点：如果存在列表构造函数， { 10 } 会匹配列表构造函数；如果不存在，则匹配单参数构造函数。这意味着具体行为取决于列表构造函数是否存在！通常可以假定容器都拥有列表构造函数。

Warning  警告

If a class does not have a list constructor but then one is added later, this will change which constructor is called for all objects initialized using a non-empty initializer list.
如果一个类原本没有列表构造函数，但后来添加了一个，这将改变所有使用非空初始化列表初始化的对象所调用的构造函数。

v6 and v7 are both initialized using empty initializer lists. In this case, the default constructor takes precedence.
v6 和 v7 都使用空初始化列表进行初始化。在这种情况下，默认构造函数优先。

To summarize, list initializers are generally designed to allow us to initialize a container with a list of element values, and should be used for that purpose. That is what we want the majority of the time anyway. Therefore, { 10 } is appropriate if 10 is meant to be an element value. If 10 is meant to be an argument to a non-list constructor of a container, use direct initialization.
总结来说，列表初始化通常设计用于允许我们用元素值列表初始化容器，并且应该为此目的而使用。这无论如何都是我们大多数时候想要的。因此，如果 10 是作为元素值，那么 { 10 } 是合适的。如果 10 是作为容器非列表构造函数的参数，请使用直接初始化。

Best practice  最佳实践

When constructing a container (or any type that has a list constructor) with initializers that are not element values, use direct initialization.
当使用非元素值的初始化器构造容器（或任何具有列表构造函数的类型）时，请使用直接初始化。

*/