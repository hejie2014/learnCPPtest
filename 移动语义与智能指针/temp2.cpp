#include <iostream>

template <typename T>
class Auto_ptr3
{
    T *m_ptr{};

public:
    Auto_ptr3(T *ptr = nullptr)
        : m_ptr{ptr}
    {
    }

    ~Auto_ptr3()
    {
        delete m_ptr;
    }

    // Copy constructor
    // Do deep copy of a.m_ptr to m_ptr
    Auto_ptr3(const Auto_ptr3 &a)
    {
        m_ptr = new T;
        *m_ptr = *a.m_ptr;
    }

    // Copy assignment
    // Do deep copy of a.m_ptr to m_ptr
    Auto_ptr3 &operator=(const Auto_ptr3 &a)
    {
        // Self-assignment detection
        if (&a == this)
            return *this;

        // Release any resource we're holding
        delete m_ptr;

        // Copy the resource
        m_ptr = new T;
        *m_ptr = *a.m_ptr;

        return *this;
    }

    T &operator*() const { return *m_ptr; }
    T *operator->() const { return m_ptr; }
    bool isNull() const { return m_ptr == nullptr; }
};

class Resource
{
public:
    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

Auto_ptr3<Resource> generateResource()
{
    Auto_ptr3<Resource> res{new Resource};
    return res; // this return value will invoke the copy constructor
}

int main()
{
    Auto_ptr3<Resource> mainres;
    mainres = generateResource(); // this assignment will invoke the copy assignment

    return 0;
}
/*
Resource acquired
Resource acquired
Resource destroyed
Resource acquired
Resource destroyed
Resource destroyed
*/
/*
Resource acquired : // generateResource() 内部
Resource acquired : // 拷贝赋值
Resource destroyed
Resource destroyed
注意：如果编译器省略了函数 generateResource() 的返回值，你可能只会看到 4 条输出）
*/

/*
Let’s take a closer look. There are 6 key steps that happen in this program (one for each printed message):
让我们仔细分析。该程序共涉及 6 个关键步骤（对应每条打印信息）：

Inside generateResource(), local variable res is created and initialized with a dynamically allocated Resource, which causes the first “Resource acquired”.
在 generateResource() 内部，局部变量 res 被创建并用动态分配的 Resource 初始化，这触发了第一次“Resource acquired”。
Res is returned back to main() by value. We return by value here because res is a local variable -- it can’t be returned by address or reference because res will be destroyed when generateResource() ends. So res is copy constructed into a temporary object. Since our copy constructor does a deep copy, a new Resource is allocated here, which causes the second “Resource acquired”.
Res 通过值返回给 main()。这里我们选择按值返回，因为 res 是局部变量——它不能通过地址或引用返回，因为当 generateResource() 结束时 res 会被销毁。因此，res 通过拷贝构造复制到一个临时对象中。由于我们的拷贝构造函数执行深拷贝，这里会分配一个新的 Resource，从而触发第二次“Resource acquired”。
Res goes out of scope, destroying the originally created Resource, which causes the first “Resource destroyed”.
Res 超出作用域，销毁最初创建的 Resource，导致第一次输出“Resource destroyed”。
The temporary object is assigned to mainres by copy assignment. Since our copy assignment also does a deep copy, a new Resource is allocated, causing yet another “Resource acquired”.
临时对象通过拷贝赋值被赋值给 mainres。由于我们的拷贝赋值也执行深拷贝，因此会分配一个新的 Resource，导致又一次“Resource acquired”。
The assignment expression ends, and the temporary object goes out of expression scope and is destroyed, causing a “Resource destroyed”.
赋值表达式结束，临时对象离开表达式作用域并被销毁，导致"资源已销毁"。
At the end of main(), mainres goes out of scope, and our final “Resource destroyed” is displayed.
在 main()函数末尾，mainres 离开作用域，显示最后的"资源已销毁"。
So, in short, because we call the copy constructor once to copy construct res to a temporary, and copy assignment once to copy the temporary into mainres, we end up allocating and destroying 3 separate objects in total.
简而言之，由于我们调用了一次拷贝构造函数将 res 复制构造为临时对象，又调用了一次拷贝赋值将临时对象复制到 mainres 中，最终总共分配并销毁了 3 个独立的对象。
*/

/*
这是一个非常深刻且重要的问题！你问到了C++中一个核心的优化机制：**拷贝省略**，以及C++17引入的**保证的拷贝省略**。

简单来说：**按值传递或返回时省略拷贝构造函数，不仅不会有问题，反而是C++标准鼓励的行为，它能极大提升性能。**

下面我为你详细解释为什么它是安全的，以及它是如何工作的。

---

### 1. 为什么省略拷贝构造函数是安全的？（核心原理：原位构造）

当你按值传递或返回对象时，如果编译器决定省略拷贝，它并不是“偷偷地把原本该拷贝的对象删了”，而是**从根本上改变了对象的内存布局和构造位置**。

这叫做**原位构造**。

**按值返回的例子：**
```cpp
Resource createResource() {
    Resource r; // 局部对象
    return r;   // 按值返回
}

int main() {
    Resource res = createResource();
}
```
*   **没有省略时：** 在 `createResource` 内部构造 `r` -> 函数返回时，把 `r` 拷贝给 `main` 中的 `res` -> 销毁 `r`。（两次构造，一次拷贝，一次析构）
*   **有省略时：** 编译器直接把 `main` 中的 `res` 的内存地址传递给 `createResource` 函数。在 `createResource` 内部执行 `Resource r;` 时，**直接在 `res` 的内存位置上构造对象**。函数返回时，不需要拷贝，也不需要销毁局部对象 `r`，因为 `r` 就是 `res`。（一次构造，一次析构）

既然对象直接就在它最终应该在的地方被构造了，中间的拷贝和析构自然就是多余的，省略它们绝对安全。

---

### 2. C++ 标准的演进：从“偷偷优化”到“强制保证”

在历史上，编译器做这种优化其实是“违规”的，因为C++标准规定拷贝构造函数必须被调用。但为了性能，编译器还是做了，这就是著名的 **NRVO (Named Return Value Optimization，命名返回值优化)** 和 **RVO (Return Value Optimization)**。

#### C++17 之前：非强制省略
在 C++17 之前，即使编译器省略了拷贝，**拷贝构造函数也必须是可访问且合法的**。如果你把拷贝构造函数删除了（`delete`），编译器可能会报错，因为标准要求它“哪怕不调用，也得检查一下能不能调用”。

#### C++17 及以后：保证的拷贝省略
C++17 彻底解决了这个问题。标准重新定义了“值类别”和对象的构造规则。对于纯右值（Prvalue，比如临时对象），C++17**强制要求**省略拷贝构造函数。

这意味着在 C++17 之后，你可以写出这样的代码：
```cpp
class Resource {
public:
    Resource() { std::cout << "Acquired\n"; }
    ~Resource() { std::cout << "Destroyed\n"; }

    // 删除拷贝构造函数！
    Resource(const Resource&) = delete;
};

Resource createResource() {
    return Resource(); // 返回纯右值，C++17 保证不调用拷贝构造！
}

int main() {
    Resource res = createResource(); // 完全合法，直接原位构造！
}
```
因为根本没有拷贝这回事了，所以删除拷贝构造函数也不会有任何问题。

---

### 3. 回到你的代码：为什么你看到了多余的输出？

你提供的输出：
```text
Resource acquired
Resource acquired
Resource destroyed   <-- 多出的析构
Resource acquired    <-- 多出的构造
Resource destroyed
Resource destroyed
```

这说明**在你的编译环境下，拷贝省略没有生效（或者只生效了一部分）**。这通常发生在以下情况：

1.  **按值传递参数且未使用 `const &`**：
    ```cpp
    void useResource(Resource r) { ... }
    ```
    当你调用 `useResource(obj)` 时，`obj` 是一个左值，必须通过拷贝构造来生成参数 `r`。**对于按值传递左值参数，C++17 不会强制省略拷贝**，因为左值既有的内存位置不能随便改变。

2.  **返回值情况复杂，导致 NRVO 失效**：
    如果函数内部有多个返回路径返回不同的命名变量，编译器无法确定该省略哪一个的拷贝，NRVO 就会失效。
    ```cpp
    Resource createResource(bool flag) {
        Resource r1;
        Resource r2;
        if (flag) return r1; // NRVO 失效！编译器不知道该把r1还是r2原位构造
        return r2;
    }
    ```

3.  **编译器优化等级较低**：可能是在 Debug 模式下编译，没有开启优化（如 GCC/Clang 的 `-O0`）。

---

### 4. 最佳实践：如何写出保证省略拷贝的代码？

1.  **对于函数参数**：如果你不需要修改传入的对象，**永远使用 `const &` 传递**，而不是按值传递。
    ```cpp
    void useResource(const Resource& r); // 绝对不会触发拷贝
    ```

2.  **对于函数返回值**：
    *   **放心地按值返回**：只要函数返回的是局部变量（`return r;`）或临时对象（`return Resource();`），现代编译器几乎 100% 会触发 NRVO/RVO。
    *   **不要返回局部变量的引用或指针**：这是悬垂引用，会导致崩溃。
    *   **保持返回路径单一**：尽量让函数只有一个 `return` 语句返回同一个局部变量，以帮助编译器做 NRVO。

**总结：** 省略拷贝构造函数不仅没有问题，而且是现代C++追求零开销抽象的基石。你看到的多次构造/析构正是因为拷贝**没有被省略**造成的，通过使用引用传递和现代C++的返回值规则，可以完全消除这些不必要的开销。
*/