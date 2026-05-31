/*
考虑这样一种情况：一个普通的"裸"指针持有某个对象的地址，随后该对象被销毁。此时这个指针便成为悬空指针，解引用该指针将导致未定义行为。更糟糕的是，我们无法判断一个持有非空地址的指针是否已经悬空。这正是裸指针存在危险性的重要原因之一。

Because std::weak_ptr won’t keep an owned resource alive, it’s similarly possible for a std::weak_ptr to be left pointing to a resource that has been deallocated by a std::shared_ptr. However, std::weak_ptr has a neat trick up its sleeve -- because it has access to the reference count for an object, it can determine if it is pointing to a valid object or not! If the reference count is non-zero, the resource is still valid. If the reference count is zero, then the resource has been destroyed.
由于 std::weak_ptr 不会保持所拥有的资源存活，因此同样可能出现 std::weak_ptr 指向已被 std::shared_ptr 释放的资源的情况。不过 std::weak_ptr 有一个巧妙之处——因为它能访问对象的引用计数，所以可以判断自己指向的是否是有效对象！如果引用计数非零，则资源仍然有效。如果引用计数为零，则资源已被销毁。

The easiest way to test whether a std::weak_ptr is valid is to use the expired() member function, which returns true if the std::weak_ptr is pointing to an invalid object, and false otherwise.
测试 std::weak_ptr 是否有效的最简单方法是使用 expired() 成员函数，如果 std::weak_ptr 指向无效对象则返回 true ，否则返回 false 。
*/

// h/t to reader Waldo for an early version of this example
#include <iostream>
#include <memory>

class Resource
{
public:
    Resource() { std::cerr << "Resource acquired\n"; }
    ~Resource() { std::cerr << "Resource destroyed\n"; }
};

// Returns a std::weak_ptr to an invalid object
std::weak_ptr<Resource> getWeakPtr()
{
    auto ptr{std::make_shared<Resource>()};
    return std::weak_ptr<Resource>{ptr};
} // ptr goes out of scope, Resource destroyed

// Returns a dumb pointer to an invalid object
Resource *getDumbPtr()
{
    auto ptr{std::make_unique<Resource>()};
    return ptr.get();
} // ptr goes out of scope, Resource destroyed

int main()
{
    auto dumb{getDumbPtr()};
    // getDumbPtr() 返回一个裸指针，指向一个已经销毁的资源;dumb 指向一个悬空指针；不为 nullptr但是指向的资源已经销毁
    std::cout << "Our dumb ptr is: " << ((dumb == nullptr) ? "nullptr\n" : "non-null\n");

    auto weak{getWeakPtr()};
    // getWeakPtr() 返回一个 std::weak_ptr，指向一个已经销毁的资源;weak.expired() 返回 true
    std::cout << "Our weak ptr is: " << ((weak.expired()) ? "expired\n" : "valid\n");

    return 0;
}
/*
这段代码完美地展示了**原生指针（Raw Pointer / "Dumb" Pointer）**和 **`std::weak_ptr`** 在面对**悬垂指针（Dangling Pointer，即指向已销毁对象的指针）**时的巨大差异。

核心结论是：**原生指针无法知道它指向的对象是否已经被销毁，而 `std::weak_ptr` 知道。**

我们按照代码的执行顺序，一步步来解析这 6 行输出是怎么来的：

---

### 第一部分：测试原生指针 `getDumbPtr()`

**执行代码：** `auto dumb{ getDumbPtr() };`

1. **`Resource acquired`**
   进入 `getDumbPtr()` 函数。`std::make_unique<Resource>()` 在堆区动态分配了一个 `Resource` 对象。此时调用了 `Resource` 的构造函数，打印出第一句话。
2. **`Resource destroyed`**
   函数准备返回 `ptr.get()`（即这个对象所在的内存地址，比如 `0x1234abcd`）。
   **关键点来了**：函数执行完毕，局部变量 `ptr`（一个 `unique_ptr`）离开了作用域。`unique_ptr` 的特性是离开作用域时会自动销毁它管理的对象。于是 `Resource` 的析构函数被调用，打印出第二句话。
3. **`Our dumb ptr is: non-null`**
   回到 `main` 函数，变量 `dumb` 接收了刚才返回的内存地址（`0x1234abcd`）。
   然后代码检查 `dumb == nullptr`。因为 `dumb` 里面确实存着一个真实的内存地址（虽然那个地址上的对象已经灰飞烟灭了），它**并不是空指针 (nullptr)**。
   所以打印出 `non-null`。
   *危险警告：此时的 `dumb` 就是一个典型的**悬垂指针**。如果你尝试解引用它（比如 `dumb->doSomething()`），程序会崩溃或产生未定义行为。*

---

### 第二部分：测试弱引用指针 `getWeakPtr()`

**执行代码：** `auto weak{ getWeakPtr() };`

4. **`Resource acquired`**
   进入 `getWeakPtr()` 函数。`std::make_shared<Resource>()` 再次创建了一个新的 `Resource` 对象。调用构造函数，打印出第四句话。此时该对象的强引用计数（shared count）为 1。
5. **`Resource destroyed`**
   函数用这个 `shared_ptr` 创建了一个 `weak_ptr` 并返回。
   **关键点又来了**：函数执行完毕，局部变量 `ptr`（`shared_ptr`）离开作用域被销毁。因为它是唯一管理这个 `Resource` 的强引用，所以强引用计数降为 0。`Resource` 对象被销毁，调用析构函数，打印出第五句话。
6. **`Our weak ptr is: expired`**
   回到 `main` 函数，变量 `weak` 接收了返回的 `weak_ptr`。
   然后代码检查 `weak.expired()`。`weak_ptr` 内部有一个机制（通过控制块 Control Block）来监视原始对象的寿命。因为刚才 `shared_ptr` 已经把对象销毁了（强引用计数为 0），`weak_ptr` **聪明地察觉到了这一点**。
   因此 `weak.expired()` 返回 `true`（已过期），打印出 `expired`。

---

### 总结

这段代码的教学意义在于告诉你：
* **Dumb Pointer (原生指针)** 很“笨”：对象死没死它根本不知道，它只死死记住对象生前的住址。你一旦访问这个地址，就会发生危险。
* **Weak Pointer (弱引用智能指针)** 很“聪明”：它不仅指向对象，还会监视对象的存活状态。在访问对象前，你可以通过 `expired()` 判断对象是否还活着，从而写出绝对安全的内存访问代码。
*/
/*
Resource acquired
Resource destroyed
Our dumb ptr is: non-null
Resource acquired
Resource destroyed
Our weak ptr is: expired


Both getDumbPtr() and getWeakPtr() use a smart pointer to allocate a Resource -- this smart pointer ensures that the allocated Resource will be destroyed at the end of the function. When getDumbPtr() returns a Resource*, it returns a dangling pointer (because std::unique_ptr destroyed the Resource at the end of the function). When getWeakPtr() returns a std::weak_ptr, that std::weak_ptr is similarly pointing to an invalid object (because std::shared_ptr destroyed the Resource at the end of the function).
getDumbPtr() 和 getWeakPtr() 都使用智能指针来分配资源——这种智能指针确保分配的资源在函数结束时被销毁。当 getDumbPtr() 返回 Resource*时，它返回了一个悬空指针（因为 std::unique_ptr 在函数结束时销毁了资源）。当 getWeakPtr() 返回 std::weak_ptr 时，该 std::weak_ptr 同样指向一个无效对象（因为 std::shared_ptr 在函数结束时销毁了资源）。

Inside main(), we first test whether the returned dumb pointer is nullptr. Because the dumb pointer is still holding the address of the deallocated resource, this test fails. There is no way for main() to tell whether this pointer is dangling or not. In this case, because it is a dangling pointer, if we were to dereference this pointer, undefined behavior would result.
在 main() 函数中，我们首先测试返回的裸指针是否为 nullptr 。由于该裸指针仍然持有已释放资源的地址，因此这个测试会失败。 main() 无法判断该指针是否为悬垂指针。在这种情况下，由于它是一个悬垂指针，如果对该指针进行解引用，将导致未定义行为。

Next, we test whether weak.expired() is true. Because the reference count for the object being pointed to by weak is 0 (because the object being pointed to was already destroyed), this resolves to true. The code in main() can thus tell that weak is pointing to an invalid object, and we can conditionalize our code as appropriate!
接下来，我们测试 weak.expired() 是否为 true 。由于 weak 所指向对象的引用计数为 0 （因为该对象已被销毁），因此结果为 true 。这样， main() 中的代码就能判断出 weak 指向的是一个无效对象，我们可以据此对代码进行条件化处理！

Note that if a std::weak_ptr is expired, then we shouldn’t call lock() on it, because the object being pointed to has already been destroyed, so there is no object to share. If you do call lock() on an expired std::weak_ptr, it will return a std::shared_ptr to nullptr.
请注意，如果 `std::weak_ptr` 已过期，则不应在其上调用 ` lock() `，因为所指向的对象已被销毁，因此没有可共享的对象。如果在已过期的 `std::weak_ptr` 上调用 ` lock() `，它将返回一个指向 ` nullptr ` 的 `std::shared_ptr`。
*/