/*
Our Tile class should have this functionality:
我们的 Tile 类应具备以下功能：

A default constructor.  默认构造函数。
A constructor that lets us create a Tile with a display value. Because we are not using 0 as a display value, we can use value 0 to identify our missing tile.
一个允许我们创建带有显示值的 Tile 的构造函数。由于我们不使用 0 作为显示值，因此可以使用值 0 来标识缺失的方块。
A getNum() access function that returns the value held by the tile.
一个 getNum() 访问函数，用于返回该方块所持有的值。
An isEmpty() member function that returns a bool indicating whether the current tile is the missing tile.
一个 isEmpty() 成员函数，返回一个布尔值，指示当前方块是否为缺失的方块。
An overloaded operator<< that will display the value held by the tile.
一个重载的 operator<< ，用于显示该瓦片所持有的值。
*/
#include <iostream>

class Tile
{
public:
    // 默认构造函数
    Tile() = default;
    // 允许我们创建带有显示值的 Tile 的构造函数
    explicit Tile(int number)
        : m_num(number)
    {
    }
    // 一个isEmpty()成员函数，返回一个bool指示当前方块是否为缺失的方块。
    bool isEmpty() const
    {
        return m_num == 0;
    }
    // 一个 getNum() 访问函数，用于返回该方块所持有的值
    int getNum() const { return m_num; }

private:
    int m_num{0};
};

std::ostream &operator<<(std::ostream &stream, Tile tile)
{
    // 根据数据的位数，输出相应数量的空格
    if (tile.getNum() > 9)                      // if two digit number
        stream << " " << tile.getNum() << " ";  // - 10 -
    else if (tile.getNum() > 0)                 // if one digit number
        stream << "  " << tile.getNum() << " "; //-- 8 -
    else if (tile.getNum() == 0)                // if empty spot
        stream << "    ";                       // -- --
    return stream;
}

int main()
{
    Tile tile1{10};
    Tile tile2{8};
    Tile tile3{0}; // the missing tile
    Tile tile4{1};

    std::cout << "0123456789ABCDEF\n"; // to make it easy to see how many spaces are in the next line
    std::cout << tile1 << tile2 << tile3 << tile4 << '\n';

    std::cout << std::boolalpha << tile1.isEmpty() << ' ' << tile3.isEmpty() << '\n';
    std::cout << "Tile 2 has number: " << tile2.getNum() << "\nTile 4 has number: " << tile4.getNum() << '\n';

    return 0;
}
/*
Step #3  > 第三步

Goal: Create a solved board (4×4 grid of tiles) and display it on the screen.
目标：创建一个已解谜的棋盘（4×4 的方块网格）并在屏幕上显示。

Define a Board class that will represent 4×4 grid of tiles. A newly created Board object should be in the solved state. To display the board, first print g_consoleLines (defined in code snippet below) empty lines and then print the board itself. Doing so will ensure that any prior output is pushed out of view so that only the current board is visible on the console.
定义一个表示 4×4 方块网格的 Board 类。新创建的 Board 对象应处于已解谜状态。要显示棋盘，先打印 g_consoleLines （在下方代码片段中定义）个空行，再打印棋盘本身。这样做可以确保之前的输出被推出视野，使控制台上仅显示当前棋盘。

Why initiate the board in the solved state? When you buy a physical version of these puzzles, the puzzles typically start in the solved state -- you have to manually mix them up (by sliding tiles around) before trying to solve them. We will mimic that process in our program (we’ll do the mixing up in a future step).
为什么将棋盘初始化为已解决状态？当你购买这些实体解谜玩具时，它们通常以已解决状态呈现——你需要先手动打乱（通过滑动方块）才能开始解谜。我们将在程序中模拟这一过程（后续步骤中会实现打乱功能）。

Hide Tasks  隐藏任务

The Board class should have the following functionality:
Board 类应具备以下功能：

A constexpr symbolic constant, set to the size of the grid (you can assume the grid is square).
一个 constexpr 符号常量，设置为网格的大小（你可以假设网格是正方形的）。
A two-dimentional array of Tile objects, which will hold our 16 numbers. These should start in the solved state.
一个由 Tile 对象组成的二维数组，用于存放我们的 16 个数字。这些数字应从已解决状态开始。
A default constructor.  默认构造函数。
An overloaded operator<< which will print N blank lines (where N = the value of g_consoleLines) and then draw the board to the console.
一个重载的 operator<< ，它将打印 N 个空行（其中 N = g_consoleLines 的值），然后将棋盘绘制到控制台。
*/

#include <iostream>
// Increase amount of new lines if your board isn't
// at the very bottom of the console
constexpr int g_consoleLines{25}; // 增加新行的数量，如果你的棋盘不在控制台的底部
class Tile
{
public:
    // 默认构造函数
    Tile() = default;
    // 允许我们创建带有显示值的 Tile 的构造函数
    explicit Tile(int number)
        : m_num(number)
    {
    }
    // 一个isEmpty()成员函数，返回一个bool指示当前方块是否为缺失的方块。
    bool isEmpty() const
    {
        return m_num == 0;
    }
    // 一个 getNum() 访问函数，用于返回该方块所持有的值
    int getNum() const { return m_num; }

private:
    int m_num{0};
};

std::ostream &operator<<(std::ostream &stream, Tile tile)
{
    // 根据数据的位数，输出相应数量的空格
    if (tile.getNum() > 9)                      // if two digit number
        stream << " " << tile.getNum() << " ";  // - 10 -
    else if (tile.getNum() > 0)                 // if one digit number
        stream << "  " << tile.getNum() << " "; //-- 8 -
    else if (tile.getNum() == 0)                // if empty spot
        stream << "    ";                       // -- --
    return stream;
}

// 定义一个表示 4×4 方块网格的 Board 类。新创建的 Board 对象应处于已解决状态。要显示棋盘，先打印 g_consoleLines （在下方代码片段中定义）个空行，再打印棋盘本身。这样做可以确保之前的输出被推出视野，使控制台上仅显示当前棋盘。
class Board
{
public:
    // 默认构造函数
    Board() = default;
    // 一个 overloaded operator<< ，它将打印 N 个空行（其中 N = g_consoleLines 的值），然后将棋盘绘制到控制台。
    friend std::ostream &operator<<(std::ostream &stream, const Board &board)
    {
        // Before drawing always print some empty lines
        // so that only one board appears at a time
        // and it's always shown at the bottom of the window
        // because console window scrolls automatically when there is no
        // enough space.
        // 在绘制之前总是打印一些空行
        for (int i = 0; i < g_consoleLines; ++i)
            std::cout << '\n';
        // 打印棋盘本身
        for (int y = 0; y < s_size; ++y)
        {
            for (int x = 0; x < s_size; ++x)
                stream << board.m_tiles[y][x];
            stream << '\n';
        }

        return stream;
    }

private:
    static constexpr int s_size{4};
    Tile m_tiles[s_size][s_size]{
        Tile{1}, Tile{2}, Tile{3}, Tile{4},
        Tile{5}, Tile{6}, Tile{7}, Tile{8},
        Tile{9}, Tile{10}, Tile{11}, Tile{12},
        Tile{13}, Tile{14}, Tile{15}, Tile{0}};
};

int main()
{
    Board board{};
    std::cout << board;

    return 0;
}
/*
Step #4  > 步骤 #4

Goal: In this step, we’ll allow the user to repeatedly input game commands, handle invalid input, and implement the quit game command.
目标：在此步骤中，我们将允许用户重复输入游戏指令，处理无效输入，并实现退出游戏指令。

These are the 5 commands our game will support (each of which will be input as a single character):
我们的游戏将支持以下 5 条指令（每条指令将以单个字符形式输入）：

‘w’ - slide tile up
'w' - 向上滑动方块
‘a’ - slide tile left
'a' - 向左滑动方块
‘s’ - slide tile down
's' - 向下滑动瓦片
‘d’ - slide tile right
‘d’ - 向右滑动方块
‘q’ - quit game  ‘q’ - 退出游戏
When the user runs the game, the following should occur:
当用户运行游戏时，应出现以下情况：

The (solved) board should be printed to the console.
（已解出的）棋盘应打印到控制台。
The program should repeatedly get valid game commands from the user. If the user enters an invalid command or extraneous input, ignore it.
课程应持续从用户处获取有效的游戏指令。若用户输入无效指令或多余内容，则忽略该输入。
For each valid game command:
针对每条有效游戏指令：

Print "Valid command: " and the character the user input.
输出 "Valid command: " 及用户输入的字符。
If the command is the quit command, also print "\n\nBye!\n\n" and then quit the app.
若指令为退出指令，则同样输出 "\n\nBye!\n\n" 后退出应用程序。
Because our user input routines do not need to maintain any state, implement them inside a namespace named UserInput.
由于我们的用户输入例程无需维护任何状态，请将它们实现在名为 UserInput 的命名空间内。
*/

#include <iostream>
// Increase amount of new lines if your board isn't
// at the very bottom of the console
constexpr int g_consoleLines{25}; // 增加新行的数量，如果你的棋盘不在控制台的底部

namespace UserInput
{
    // 一个函数，用于检查用户输入的字符是否为有效的游戏命令。
    bool isValidCommand(char ch)
    {
        return ch == 'w' || ch == 'a' || ch == 's' || ch == 'd' || ch == 'q';
    }

    // 清空输入缓冲区，直到遇到换行符为止。
    void ignoreLine()
    {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    // 获取用户输入的字符
    char getCharacter()
    {
        char operation{};
        std::cin >> operation;
        ignoreLine(); // remove any extraneous input
        return operation;
    }

    /**
     * 从用户获取有效命令的函数
     * 该函数会持续获取用户输入，直到输入一个有效的命令为止
     * @return 返回用户输入的有效命令字符
     */
    char getCommandFromUser()
    {
        char ch{}; // 初始化命令字符变量ch为空字符
                   // 循环获取用户输入，直到输入的命令有效为止
        while (!isValidCommand(ch))
            ch = getCharacter(); // 获取用户输入的字符

        return ch; // 返回有效的命令字符
    }
};

class Tile
{
public:
    // 默认构造函数
    Tile() = default;
    // 允许我们创建带有显示值的 Tile 的构造函数
    explicit Tile(int number)
        : m_num(number)
    {
    }
    // 一个isEmpty()成员函数，返回一个bool指示当前方块是否为缺失的方块。
    bool isEmpty() const
    {
        return m_num == 0;
    }
    // 一个 getNum() 访问函数，用于返回该方块所持有的值
    int getNum() const { return m_num; }

private:
    int m_num{0};
};

std::ostream &operator<<(std::ostream &stream, Tile tile)
{
    // 根据数据的位数，输出相应数量的空格
    if (tile.getNum() > 9)                      // if two digit number
        stream << " " << tile.getNum() << " ";  // - 10 -
    else if (tile.getNum() > 0)                 // if one digit number
        stream << "  " << tile.getNum() << " "; //-- 8 -
    else if (tile.getNum() == 0)                // if empty spot
        stream << "    ";                       // -- --
    return stream;
}

// 定义一个表示 4×4 方块网格的 Board 类。新创建的 Board 对象应处于已解决状态。要显示棋盘，先打印 g_consoleLines （在下方代码片段中定义）个空行，再打印棋盘本身。这样做可以确保之前的输出被推出视野，使控制台上仅显示当前棋盘。
class Board
{
public:
    // 默认构造函数
    Board() = default;
    // 一个 overloaded operator<< ，它将打印 N 个空行（其中 N = g_consoleLines 的值），然后将棋盘绘制到控制台。
    friend std::ostream &operator<<(std::ostream &stream, const Board &board)
    {
        // Before drawing always print some empty lines
        // so that only one board appears at a time
        // and it's always shown at the bottom of the window
        // because console window scrolls automatically when there is no
        // enough space.
        // 在绘制之前总是打印一些空行
        for (int i = 0; i < g_consoleLines; ++i)
            std::cout << '\n';
        // 打印棋盘本身
        for (int y = 0; y < s_size; ++y)
        {
            for (int x = 0; x < s_size; ++x)
                stream << board.m_tiles[y][x];
            stream << '\n';
        }

        return stream;
    }

private:
    static constexpr int s_size{4};
    Tile m_tiles[s_size][s_size]{
        Tile{1}, Tile{2}, Tile{3}, Tile{4},
        Tile{5}, Tile{6}, Tile{7}, Tile{8},
        Tile{9}, Tile{10}, Tile{11}, Tile{12},
        Tile{13}, Tile{14}, Tile{15}, Tile{0}};
};

int main()
{
    Board board{};
    std::cout << board;
    while (true)
    {
        char ch{UserInput::getCommandFromUser()};

        // If we reach the line below, "ch" will ALWAYS be a correct command!
        std::cout << "Valid command: " << ch << '\n';

        // Handle non-direction commands
        if (ch == 'q')
        {
            std::cout << "\n\nBye!\n\n";
            return 0;
        }
    }
    return 0;
}
/*
Step #5  > 步骤 #5

Goal: Implement a helper class that will make it easier for us to handle directional commands.
目标：实现一个辅助类，帮助我们更轻松地处理方向指令。

After implementing the prior step, we can accept commands from the user (as characters ‘w’, ‘a’, ‘s’, ‘d’, and ‘q’). These characters are essentially magic numbers in our code. While it’s fine to handle these commands in our UserInput namespace and function main(), we don’t want to propagate them throughout our whole program. For example, the Board class should have no knowledge of what ‘s’ means.
完成上一步后，我们可以接收用户指令（以字符'w'、'a'、's'、'd'和'q'形式）。这些字符本质上是我们代码中的魔法数字。虽然在 UserInput 命名空间和 main() 函数中处理这些指令尚可接受，但我们不希望它们扩散到整个程序。例如， Board 类完全不需要知道's'的含义。

Implement a helper class named Direction, which will allow us to create objects that represent the cardinal directions (up, left, down, or right). operator- should return the opposite direction, and operator<< should print the direction to the console. We will also need a member function that will return a Direction object containing a random direction. Lastly, add a function to namespace UserInput that converts a directional game command (‘w’, ‘a’, ‘s’, or ‘d’) to a Direction object.
实现一个名为 Direction 的辅助类，该类允许我们创建表示基本方向（上、左、下或右）的对象。 operator- 应返回相反方向， operator<< 应将方向打印到控制台。我们还需要一个成员函数，用于返回包含随机方向的 Direction 对象。最后，在命名空间 UserInput 中添加一个函数，将方向性游戏命令（'w'、'a'、's' 或 'd'）转换为 Direction 对象。

The more we can use Direction instead of directional game commands, the easier our code will be to read and understand.
我们越能用 Direction 代替方向性游戏命令，代码就越容易阅读和理解。

Hide Tasks  隐藏任务

Implement the class Direction, which has:
实现类 Direction ，该类具有：

A public nested enum named Type with enumerators up, down, left, right, and maxDirections.
一个名为 Type 的公共嵌套枚举，包含枚举值 up 、 down 、 left 、 right 和 maxDirections 。
A private member that stores the actual direction.
一个用于存储实际方向的私有成员。
A single argument constructor which allows us to initialize a Direction with a Type initializer.
一个单参数构造函数，允许我们使用 Type 初始化器来初始化 Direction 。
An overloaded operator-, which takes a Direction and returns the opposite Direction.
一个重载的 operator- ，它接受一个 Direction 并返回相反的 Direction。
An overloaded operator<<, which outputs the Direction name to the console.
重载的 operator<< ，用于将 Direction 名称输出到控制台。
A static function that returns a Direction with a randomized Type. You can use the Random::get() function from the “Random.h” header to generate a random number.
一个静态函数，返回一个具有随机 Type 的 Direction。你可以使用 "Random.h" 头文件中的 Random::get() 函数来生成随机数。
Also, in the UserInput namespace, add the following:
另外，在 UserInput 命名空间中，添加以下内容：

A function that will convert a directional game command (character) to a Direction object.
一个将方向游戏命令（字符）转换为 Direction 对象的函数。
*/
#include <cassert>
#include <iostream>
#include <limits>
#include "Random.h"

// Increase amount of new lines if your board isn't
// at the very bottom of the console
constexpr int g_consoleLines{25}; // 增加新行的数量，如果你的棋盘不在控制台的底部

// 定义一个方向类
class Direction
{
public:
    enum Type
    {
        up,
        down,
        left,
        right,
        maxDirections,
    };

    Direction(Type type)
        : m_type(type)
    {
    }

    // 返回一个枚举值
    Type getType() const
    {
        return m_type;
    }
    // 重载 - 运算符，返回相反的方向
    Direction operator-() const
    {
        // switch 语句，根据方向返回相反的方向
        switch (m_type)
        {
        case up:
            return Direction{down};
        case down:
            return Direction{up};
        case left:
            return Direction{right};
        case right:
            return Direction{left};
        default:
            break;
        }

        assert(0 && "Unsupported direction was passed!");
        return Direction{up};
    }

    // 获取一个随机枚举值；也就是方向
    static Direction getRandomDirection()
    {
        // 0-4 的随机数; 显示转换为 Type
        Type random{static_cast<Type>(Random::get(0, Type::maxDirections - 1))};
        return Direction{random};
    }

private:
    Type m_type{};
};

std::ostream &operator<<(std::ostream &stream, Direction dir)
{
    switch (dir.getType())
    {
    case Direction::up:
        return (stream << "up");
    case Direction::down:
        return (stream << "down");
    case Direction::left:
        return (stream << "left");
    case Direction::right:
        return (stream << "right");
    default:
        break;
    }

    assert(0 && "Unsupported direction was passed!");
    return (stream << "unknown direction");
}

namespace UserInput
{
    // 一个函数，用于检查用户输入的字符是否为有效的游戏命令。
    bool isValidCommand(char ch)
    {
        return ch == 'w' || ch == 'a' || ch == 's' || ch == 'd' || ch == 'q';
    }

    // 清空输入缓冲区，直到遇到换行符为止。
    void ignoreLine()
    {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    // 获取用户输入的字符
    char getCharacter()
    {
        char operation{};
        std::cin >> operation;
        ignoreLine(); // remove any extraneous input
        return operation;
    }

    /**
     * 从用户获取有效命令的函数
     * 该函数会持续获取用户输入，直到输入一个有效的命令为止
     * @return 返回用户输入的有效命令字符
     */
    char getCommandFromUser()
    {
        char ch{}; // 初始化命令字符变量ch为空字符
                   // 循环获取用户输入，直到输入的命令有效为止
        while (!isValidCommand(ch))
            ch = getCharacter(); // 获取用户输入的字符

        return ch; // 返回有效的命令字符
    }

    /**
     * 将字符转换为方向枚举
     * @param ch 输入的字符，可以是'w','s','a','d'分别代表上下左右
     * @return 返回对应的方向枚举值
     */
    Direction charToDirection(char ch)
    {
        switch (ch) // 使用switch语句根据输入字符返回对应方向
        {
        case 'w':
            return Direction{Direction::up}; // 当输入为'w'时，返回向上方向
        case 's':
            return Direction{Direction::down}; // 当输入为's'时，返回向下方向
        case 'a':
            return Direction{Direction::left}; // 当输入为'a'时，返回向左方向
        case 'd':
            return Direction{Direction::right}; // 当输入为'd'时，返回向右方向
        }

        // 如果输入不是支持的字符，触发断言错误
        assert(0 && "Unsupported direction was passed!");
        // 默认返回向上方向（虽然理论上不会执行到这里）
        return Direction{Direction::up};
    }
};

class Tile
{
public:
    // 默认构造函数
    Tile() = default;
    // 允许我们创建带有显示值的 Tile 的构造函数
    explicit Tile(int number)
        : m_num(number)
    {
    }
    // 一个isEmpty()成员函数，返回一个bool指示当前方块是否为缺失的方块。
    bool isEmpty() const
    {
        return m_num == 0;
    }
    // 一个 getNum() 访问函数，用于返回该方块所持有的值
    int getNum() const { return m_num; }

private:
    int m_num{0};
};

std::ostream &operator<<(std::ostream &stream, Tile tile)
{
    // 根据数据的位数，输出相应数量的空格
    if (tile.getNum() > 9)                      // if two digit number
        stream << " " << tile.getNum() << " ";  // - 10 -
    else if (tile.getNum() > 0)                 // if one digit number
        stream << "  " << tile.getNum() << " "; //-- 8 -
    else if (tile.getNum() == 0)                // if empty spot
        stream << "    ";                       // -- --
    return stream;
}

// 定义一个表示 4×4 方块网格的 Board 类。新创建的 Board 对象应处于已解决状态。要显示棋盘，先打印 g_consoleLines （在下方代码片段中定义）个空行，再打印棋盘本身。这样做可以确保之前的输出被推出视野，使控制台上仅显示当前棋盘。
class Board
{
public:
    // 默认构造函数
    Board() = default;
    // 一个 overloaded operator<< ，它将打印 N 个空行（其中 N = g_consoleLines 的值），然后将棋盘绘制到控制台。
    friend std::ostream &operator<<(std::ostream &stream, const Board &board)
    {
        // Before drawing always print some empty lines
        // so that only one board appears at a time
        // and it's always shown at the bottom of the window
        // because console window scrolls automatically when there is no
        // enough space.
        // 在绘制之前总是打印一些空行
        for (int i = 0; i < g_consoleLines; ++i)
            std::cout << '\n';
        // 打印棋盘本身
        for (int y = 0; y < s_size; ++y)
        {
            for (int x = 0; x < s_size; ++x)
                stream << board.m_tiles[y][x];
            stream << '\n';
        }

        return stream;
    }

private:
    static constexpr int s_size{4};
    Tile m_tiles[s_size][s_size]{
        Tile{1}, Tile{2}, Tile{3}, Tile{4},
        Tile{5}, Tile{6}, Tile{7}, Tile{8},
        Tile{9}, Tile{10}, Tile{11}, Tile{12},
        Tile{13}, Tile{14}, Tile{15}, Tile{0}};
};

int main()
{
    Board board{};
    std::cout << board;

    std::cout << "Generating random direction... " << Direction::getRandomDirection() << '\n';
    std::cout << "Generating random direction... " << Direction::getRandomDirection() << '\n';
    std::cout << "Generating random direction... " << Direction::getRandomDirection() << '\n';
    std::cout << "Generating random direction... " << Direction::getRandomDirection() << "\n\n";

    std::cout << "Enter a command: ";
    while (true)
    {
        char ch{UserInput::getCommandFromUser()};

        // Handle non-direction commands
        if (ch == 'q')
        {
            std::cout << "\n\nBye!\n\n";
            return 0;
        }

        // Handle direction commands
        Direction dir{UserInput::charToDirection(ch)};

        std::cout << "You entered direction: " << dir << '\n';
    }
    return 0;
}
