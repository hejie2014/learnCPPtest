#include <string_view>

class IErrorLog
{
public:
    virtual bool openLog(std::string_view filename) = 0;
    virtual bool closeLog() = 0;

    virtual bool writeError(std::string_view errorMessage) = 0;

    virtual ~IErrorLog() {} // make a virtual destructor in case we delete an IErrorLog pointer, so the proper derived destructor is called
};

#include <iostream>
#include <string>

// 具体实现类：输出到控制台的日志
class ConsoleErrorLog : public IErrorLog
{
public:
    bool openLog(std::string_view filename) override
    {
        std::cout << "Opening console log (ignoring filename: " << filename << ")\n";
        return true;
    }

    bool closeLog() override
    {
        std::cout << "Closing console log\n";
        return true;
    }

    bool writeError(std::string_view errorMessage) override
    {
        std::cout << "[ERROR] " << errorMessage << '\n';
        return true;
    }
};
// 这个函数只认 IErrorLog 接口，它不管你底层是 ConsoleLog 还是 FileLog
void doSomethingAndLog(IErrorLog &logger)
{
    // ... 做一些业务逻辑 ...
    bool errorOccurred = true;

    if (errorOccurred)
    {
        // 多态调用：运行时决定调用哪个子类的方法
        logger.writeError("Failed to do something!");
    }
}
int main()
{
    // 1. 创建具体实现类的对象
    ConsoleErrorLog consoleLog;

    // 2. 初始化
    consoleLog.openLog("test.log");

    // 3. 将具体对象作为接口引用传递（向上转型）
    doSomethingAndLog(consoleLog);

    // 4. 清理
    consoleLog.closeLog();
    /*

     Opening console log (ignoring filename: test.log)
     [ERROR] Failed to do something!
     Closing console log
    */
    return 0;
}