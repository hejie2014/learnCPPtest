#include <iostream>

class PoweredDevice
{
public:
    PoweredDevice(int power)
    {
        std::cout << "PoweredDevice: " << power << '\n';
    }
};

class Scanner : public PoweredDevice
{
public:
    Scanner(int scanner, int power)
        : PoweredDevice{power}
    {
        std::cout << "Scanner: " << scanner << '\n';
    }
};

class Printer : public PoweredDevice
{
public:
    Printer(int printer, int power)
        : PoweredDevice{power}
    {
        std::cout << "Printer: " << printer << '\n';
    }
};

class Copier : public Scanner, public Printer
{
public:
    Copier(int scanner, int printer, int power)
        : Scanner{scanner, power}, Printer{printer, power}
    {
    }
};

class PoweredDevice
{
};

class Scanner : virtual public PoweredDevice
{
};

class Printer : virtual public PoweredDevice
{
};

class Copier : public Scanner, public Printer
{
};
/*
Now, when you create a Copier class object, you will get only one copy of PoweredDevice per Copier that will be shared by both Scanner and Printer.
现在，当你创建 Copier 类对象时，每个 Copier 只会获得一份 PoweredDevice 的副本，该副本将由 Scanner 和 Printer 共享。

However, this leads to one more problem: if Scanner and Printer share a PoweredDevice base class, who is responsible for creating it? The answer, as it turns out, is Copier. The Copier constructor is responsible for creating PoweredDevice. Consequently, this is one time when Copier is allowed to call a non-immediate-parent constructor directly:
然而，这又引出了另一个问题：如果 Scanner 和 Printer 共享同一个 PoweredDevice 基类，那么该由谁来负责创建它呢？答案揭晓——由 Copier 负责。Copier 的构造函数负责创建 PoweredDevice。因此，这是唯一允许 Copier 直接调用非直接父类构造函数的情况：
*/

#include <iostream>

class PoweredDevice
{
public:
    PoweredDevice(int power)
    {
        std::cout << "PoweredDevice: " << power << '\n';
    }
};

class Scanner : virtual public PoweredDevice // note: PoweredDevice is now a virtual base class
{
public:
    Scanner(int scanner, int power)
        : PoweredDevice{power} // this line is required to create Scanner objects, but ignored in this case
    {
        std::cout << "Scanner: " << scanner << '\n';
    }
};

class Printer : virtual public PoweredDevice // note: PoweredDevice is now a virtual base class
{
public:
    Printer(int printer, int power)
        : PoweredDevice{power} // this line is required to create Printer objects, but ignored in this case
    {
        std::cout << "Printer: " << printer << '\n';
    }
};

class Copier : public Scanner, public Printer
{
public:
    Copier(int scanner, int printer, int power)
        // 相比于直接调用 Scanner 和 Printer 的构造函数，Copier 的构造函数必须直接调用 PoweredDevice 的构造函数
        : PoweredDevice{power}, // PoweredDevice is constructed here
          Scanner{scanner, power}, Printer{printer, power}
    {
    }
};

/*
As you can see, PoweredDevice only gets constructed once.
如你所见，PoweredDevice 只被构造了一次。

There are a few details that we would be remiss if we did not mention.
有几个细节我们如果不提一下，就有些失职了。

First, for the constructor of the most derived class, virtual base classes are always created before non-virtual base classes, which ensures all bases get created before their derived classes.
首先，对于最派生类的构造函数，虚基类总是在非虚基类之前创建，这确保了所有基类都在其派生类之前被创建。

Second, note that the Scanner and Printer constructors still have calls to the PoweredDevice constructor. When creating an instance of Copier, these constructor calls are simply ignored because Copier is responsible for creating the PoweredDevice, not Scanner or Printer. However, if we were to create an instance of Scanner or Printer, those constructor calls would be used, and normal inheritance rules apply.
其次，请注意 Scanner 和 Printer 的构造函数中仍然包含对 PoweredDevice 构造函数的调用。当创建 Copier 实例时，这些构造函数调用会被直接忽略，因为负责创建 PoweredDevice 的是 Copier，而非 Scanner 或 Printer。但若我们创建的是 Scanner 或 Printer 的实例，则会使用这些构造函数调用，并遵循常规继承规则。

Third, if a class inherits one or more classes that have virtual parents, the most derived class is responsible for constructing the virtual base class. In this case, Copier inherits Printer and Scanner, both of which have a PoweredDevice virtual base class. Copier, the most derived class, is responsible for creation of PoweredDevice. Note that this is true even in a single inheritance case: if Copier singly inherited from Printer, and Printer was virtually inherited from PoweredDevice, Copier is still responsible for creating PoweredDevice.
第三，如果一个类继承了一个或多个含有虚基类的类，那么最派生类负责构造虚基类。在此例中，Copier 继承了 Printer 和 Scanner，而这两个类都拥有 PoweredDevice 虚基类。作为最派生类的 Copier 负责创建 PoweredDevice。值得注意的是，即使在单继承情况下也是如此：如果 Copier 仅继承自 Printer，而 Printer 又是虚继承自 PoweredDevice，那么 Copier 仍然负责创建 PoweredDevice。

Fourth, all classes inheriting a virtual base class will have a virtual table, even if they would normally not have one otherwise, and thus instances of the class will be larger by a pointer.
第四，所有继承虚基类的类都会拥有一个虚表，即使它们原本不需要虚表也是如此，因此类的实例会因多出一个指针而体积更大。

Because Scanner and Printer derive virtually from PoweredDevice, Copier will only be one PoweredDevice subobject. Scanner and Printer both need to know how to find that single PoweredDevice subobject, so they can access its members (because after all, they are derived from it). This is typically done through some virtual table magic (which essentially stores the offset from each subclass to the PoweredDevice subobject).
由于 Scanner 和 Printer 均从 PoweredDevice 虚继承，Copier 将仅包含一个 PoweredDevice 子对象。Scanner 和 Printer 都需要知道如何定位这个唯一的 PoweredDevice 子对象，以便访问其成员（毕竟它们都继承自该基类）。这通常通过某种虚表机制实现（本质上存储了每个子类到 PoweredDevice 子对象的偏移量）。
*/