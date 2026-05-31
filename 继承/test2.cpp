/*
While multiple inheritance seems like a simple extension of single inheritance, multiple inheritance introduces a lot of issues that can markedly increase the complexity of programs and make them a maintenance nightmare. Let’s take a look at some of these situations.
虽然多重继承看起来像是单继承的简单扩展，但多重继承会引入许多问题，这些问题会显著增加程序的复杂性，并使它们成为维护的噩梦。让我们来看看其中的一些情况。

First, ambiguity can result when multiple base classes contain a function with the same name. For example:
首先，当多个基类包含同名函数时，可能会导致歧义。例如：


*/

#include <iostream>

class USBDevice
{
private:
    long m_id{};

public:
    USBDevice(long id)
        : m_id{id}
    {
    }

    long getID() const { return m_id; }
};

class NetworkDevice
{
private:
    long m_id{};

public:
    NetworkDevice(long id)
        : m_id{id}
    {
    }

    long getID() const { return m_id; }
};

class WirelessAdapter : public USBDevice, public NetworkDevice
{
public:
    WirelessAdapter(long usbId, long networkId)
        : USBDevice{usbId}, NetworkDevice{networkId}
    {
    }
};

int main()
{
    WirelessAdapter c54G{5442, 181742};
    std::cout << c54G.getID(); // Which getID() do we call?

    return 0;
}

/*
当 c54G.getID() 被编译时，编译器会检查 WirelessAdapter 是否包含名为 getID()的函数。它没有。接着编译器会查看任何父类是否包含名为 getID()的函数。看到问题所在了吗？问题在于 c54G 实际上包含两个 getID()函数：一个继承自 USBDevice，另一个继承自 NetworkDevice。因此，这个函数调用存在歧义，如果尝试编译，将会收到编译器错误。
*/
int main()
{
    WirelessAdapter c54G{5442, 181742};
    std::cout << c54G.USBDevice::getID();

    return 0;
}