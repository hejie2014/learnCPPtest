#include <iostream>

struct GameSession
{
    // Game session data here
};

void runGame(GameSession &)
{
    throw 1;
}

void saveGame(GameSession &)
{
    // Save user's game here
}

int main()
{
    GameSession session{};

    try
    {
        runGame(session);
    }
    catch (...)
    {
        std::cerr << "Abnormal termination\n";
    }

    saveGame(session); // save the user's game (even if catch-all handler was hit)

    return 0;
}

/*
In this case, if runGame() or any of the functions it calls throws an exception that is not handled, it will be caught by this catch-all handler. The stack will be unwound in an orderly manner (ensuring destruction of local variables). This will also prevent the program from terminating immediately, giving us a chance to print an error of our choosing and save the user’s state before exiting.
在这种情况下，如果 runGame()或其调用的任何函数抛出一个未被处理的异常，它将被这个全能捕获处理器捕获。堆栈将以有序的方式展开（确保局部变量的销毁）。这也会防止程序立即终止，让我们有机会在退出前打印自定义错误信息并保存用户状态。
*/