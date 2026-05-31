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
/*

Step #6  > 第六步

Goal: Implement a helper class that will make it easier for us to index the tiles in our game board.
目标：实现一个辅助类，使我们能够更方便地索引游戏棋盘中的方块。

Our game board is a 4×4 grid of Tile, which we store in two-dimensional array member m_tiles of the Board class. We will access a given tile using its {x, y} coordinates. For example, the top left tile has coordinate {0, 0}. The tile to the right of that has coordinate {1, 0} (x becomes 1, y stays 0). The tile one down from that has coordinate {1, 1}.
我们的游戏棋盘是一个 4×4 的 Tile 网格，存储在 Board 类的二维数组成员 m_tiles 中。我们将通过其{x, y}坐标来访问特定方块。例如，左上角方块的坐标为{0, 0}。其右侧方块的坐标为{1, 0}（x 变为 1，y 保持为 0）。再向下一个方块的坐标为{1, 1}。

Since we’ll be working with coordinates a lot, create a helper class named Point that stores an {x, y} pair of coordinates. We should be able to compare two Point objects for equality and inequality. Also implement a member function named getAdjacentPoint that takes a Direction object as a parameter and returns the Point in that direction. For example, Point{1, 1}.getAdjacentPoint(Direction::right) == Point{2, 1}.
由于我们会频繁处理坐标，创建一个名为 Point 的辅助类，用于存储 {x, y} 坐标对。应能比较两个 Point 对象的相等性与不等性。同时实现一个名为 getAdjacentPoint 的成员函数，该函数以 Direction 对象为参数，返回该方向上的 Point。例如， Point{1, 1}.getAdjacentPoint(Direction::right) == Point{2, 1} 。

Hide Tasks  隐藏任务

Implement a struct named Point. This should contain:
实现一个名为 Point 的结构体。该结构体应包含：

Two public data members to store the x-axis and y-axis coordinates.
两个公共数据成员，用于存储 x 轴和 y 轴坐标。
An overloaded operator== and operator!= to compare two sets of coordinates.
重载的 operator== 和 operator!= ，用于比较两组坐标。
A const member function Point getAdjacentPoint(Direction) that returns the Point in the direction of the Direction parameter. We do not need to do any validity checking here.
一个常量成员函数 Point getAdjacentPoint(Direction) ，返回指向 Direction 参数方向的 Point。这里我们不需要进行任何有效性检查。
We’re using a struct instead of a class here because Point is simple bundle of data that would benefit little from being encapsulated.
这里我们使用结构体而非类，因为 Point 是一个简单的数据集合，封装带来的收益微乎其微。

Save your main() function from the prior step, as you’ll need it again in the next step.
保存上一步中的 main() 函数，因为下一步你还会用到它。

The following code should run and print true for every test-case:
以下代码应运行并为每个测试用例打印 true ：
*/
#include <array>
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
    // switch 语句，根据方向返回对应的字符串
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

// 定义一个点类
struct Point
{
    // 表示点的 x 和 y 坐标
    int x{};
    int y{};
    // 判断两个点是否相等
    friend bool operator==(Point p1, Point p2)
    {
        return p1.x == p2.x && p1.y == p2.y;
    }
    // 判断两个点是否不相等
    friend bool operator!=(Point p1, Point p2)
    {
        return !(p1 == p2);
    }
    // 获取相邻的点
    // 上下左右四个方向；上下与y轴有关；左右与x轴有关
    // 根据方向返回相邻的点
    Point getAdjacentPoint(Direction dir) const
    {
        switch (dir.getType())
        {
        case Direction::up:
            return Point{x, y - 1};
        case Direction::down:
            return Point{x, y + 1};
        case Direction::left:
            return Point{x - 1, y};
        case Direction::right:
            return Point{x + 1, y};
        default:
            break;
        }

        assert(0 && "Unsupported direction was passed!");
        return *this;
    }
};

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

    std::cout << std::boolalpha;
    std::cout << (Point{1, 1}.getAdjacentPoint(Direction::up) == Point{1, 0}) << '\n';
    std::cout << (Point{1, 1}.getAdjacentPoint(Direction::down) == Point{1, 2}) << '\n';
    std::cout << (Point{1, 1}.getAdjacentPoint(Direction::left) == Point{0, 1}) << '\n';
    std::cout << (Point{1, 1}.getAdjacentPoint(Direction::right) == Point{2, 1}) << '\n';
    std::cout << (Point{1, 1} != Point{2, 1}) << '\n';
    std::cout << (Point{1, 1} != Point{1, 2}) << '\n';
    std::cout << !(Point{1, 1} != Point{1, 1}) << '\n';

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

/*
Step #7  > 步骤 #7

Goal: Add the ability for players to slide the tiles on the board.
目标：为玩家添加在棋盘上滑动方块的能力。

First, we should take a closer look at how sliding tiles actually works:
首先，我们应更仔细地观察滑动方块的实际运作方式：

Given a puzzle state that looks like this:
给定一个如下所示的解谜状态：

     15   1   4
  2   5   9  12
  7   8  11  14
 10  13   6   3
When the user enters ‘w’ on the keyboard, the only tile that can go up is tile 2.
当用户在键盘上输入‘w’时，唯一能向上移动的方块是 2 。

After moving the tile, the board looks like this:
移动方块后，棋盘状态如下：

  2  15   1   4
      5   9  12
  7   8  11  14
 10  13   6   3
So, essentially what happened is we swapped the empty tile with tile 2.
所以，本质上我们做的是将空白方块与 2 号方块进行了交换。

Let’s generalize this procedure. When the user enters a directional command, we need to:
让我们来概括一下这个过程。当用户输入方向指令时，我们需要：

Locate the empty tile.  找到空白方块。
From the empty tile, find the adjacent tile that is in the direction opposite of the direction the user entered.
从空白方块出发，找到与用户输入方向相反方向的相邻方块。
If the adjacent tile is valid (it’s not off the grid), swap the empty tile and adjacent tile.
如果该相邻方块有效（未超出网格范围），则交换空白方块与相邻方块的位置。
If the adjacent tile is not valid, do nothing.
如果相邻的格子无效，则不执行任何操作。
Implement this by adding a member function moveTile(Direction) to the class Board. Add this to your game loop from step 5. If the user successfully slides a tile, the game should redraw the updated board.
在类 Board 中添加一个成员函数 moveTile(Direction) 来实现此功能。将其加入第 5 步的游戏循环中。如果用户成功滑动了一个方块，游戏应重新绘制更新后的棋盘。

Hide Tasks  隐藏任务

Implement the following member functions in our Board class:
在我们的 Board 类中实现以下成员函数：

A function which returns a bool indicating whether a given Point is valid (within our Board).
一个返回布尔值的函数，用于判断给定的 Point 是否有效（在我们的棋盘范围内）。
A function that finds and returns the position of empty tile as a Point. We could just keep track of where the empty tile is, but that introduces a class invariant, and finding the empty tile whenever we need it isn’t that expensive.
一个查找并返回空白方块位置（以 Point 表示）的函数。我们本可以持续追踪空白方块的位置，但这会引入类不变式，而每次需要时查找空白方块的开销并不大。
A function that will swap two tiles given their Point indices.
一个根据 Point 索引交换两个方块的函数。
A moveTile(Direction dir) function that will try to move a tile in a given direction and will return true if it succeeds. This function should implement the procedure outlined above.
一个 moveTile(Direction dir) 函数，尝试将方块向指定方向移动，若成功则返回 true 。该函数应实现上述流程。
Modify the main() from step 5 so that moveTile() is called if a directional command is entered. If the move was successful, redraw the board.
修改步骤 5 中的 main() ，使得当输入方向指令时调用 moveTile() 。如果移动成功，则重新绘制棋盘。
*/

#include <array>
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
    // switch 语句，根据方向返回对应的字符串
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

// 定义一个点类
struct Point
{
    // 表示点的 x 和 y 坐标
    int x{};
    int y{};
    // 判断两个点是否相等
    friend bool operator==(Point p1, Point p2)
    {
        return p1.x == p2.x && p1.y == p2.y;
    }
    // 判断两个点是否不相等
    friend bool operator!=(Point p1, Point p2)
    {
        return !(p1 == p2);
    }
    // 获取相邻的点
    // 上下左右四个方向；上下与y轴有关；左右与x轴有关
    // 根据方向返回相邻的点
    Point getAdjacentPoint(Direction dir) const
    {
        switch (dir.getType())
        {
        case Direction::up:
            return Point{x, y - 1};
        case Direction::down:
            return Point{x, y + 1};
        case Direction::left:
            return Point{x - 1, y};
        case Direction::right:
            return Point{x + 1, y};
        default:
            break;
        }

        assert(0 && "Unsupported direction was passed!");
        return *this;
    }
};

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
    // 打印空行
    static void printEmptyLines(int count)
    {
        for (int i = 0; i < count; ++i)
            std::cout << '\n';
    }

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
    // 一个 getEmptyTilePos() 成员函数，返回一个 Point 对象，表示棋盘上缺失方块的位置。
    Point getEmptyTilePos() const
    {
        // 遍历棋盘，找到缺失方块的位置
        for (int y = 0; y < s_size; ++y)
            for (int x = 0; x < s_size; ++x)
                if (m_tiles[y][x].isEmpty())
                    return {x, y};

        assert(0 && "There is no empty tile in the board!!!");
        return {-1, -1};
    }
    // 判断坐标pt是否在棋盘内
    static bool isValidTilePos(Point pt)
    {
        return (pt.x >= 0 && pt.x < s_size) && (pt.y >= 0 && pt.y < s_size);
    }
    // 交换两个方块的位置
    void swapTiles(Point pt1, Point pt2)
    {
        /*
        Tile temp = m_tiles[pt1.y][pt1.x];             // 拷贝构造/赋值
        m_tiles[pt1.y][pt1.x] = m_tiles[pt2.y][pt2.x]; // 拷贝赋值
        m_tiles[pt2.y][pt2.x] = temp;                  // 拷贝赋值
        // 1. 将 pt1 位置的元素保存到临时变量中
        auto temp = std::move(m_tiles[pt1.y][pt1.x]);
        // 2. 将 pt2 位置的元素赋值给 pt1 的位置
        m_tiles[pt1.y][pt1.x] = std::move(m_tiles[pt2.y][pt2.x]);
        // 3. 将临时变量中保存的原 pt1 元素赋值给 pt2 的位置
        m_tiles[pt2.y][pt2.x] = std::move(temp);
        */
        std::swap(m_tiles[pt1.y][pt1.x], m_tiles[pt2.y][pt2.x]);
    }

    // returns true if user moved successfully
    // 根据用户操作移动方块
    bool moveTile(Direction dir)
    {
        // 1.先获取空方块的位置
        Point emptyTile{getEmptyTilePos()};
        // 2.根据用户操作获取空方块对应的位置
        Point adj{emptyTile.getAdjacentPoint(-dir)};

        // 3.判断空方块对应的位置是否在棋盘内
        if (!isValidTilePos(adj))
            return false;
        // 3.交换空方块和对应的位置
        swapTiles(adj, emptyTile);
        return true;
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

    std::cout << std::boolalpha;
    std::cout << (Point{1, 1}.getAdjacentPoint(Direction::up) == Point{1, 0}) << '\n';
    std::cout << (Point{1, 1}.getAdjacentPoint(Direction::down) == Point{1, 2}) << '\n';
    std::cout << (Point{1, 1}.getAdjacentPoint(Direction::left) == Point{0, 1}) << '\n';
    std::cout << (Point{1, 1}.getAdjacentPoint(Direction::right) == Point{2, 1}) << '\n';
    std::cout << (Point{1, 1} != Point{2, 1}) << '\n';
    std::cout << (Point{1, 1} != Point{1, 2}) << '\n';
    std::cout << !(Point{1, 1} != Point{1, 1}) << '\n';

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
        bool userMoved{board.moveTile(dir)};
        if (userMoved)
            std::cout << board;
    }
    return 0;
}

/*
Step #8  > 第 8 步

Goal: In this step, we’ll finish our game. Randomize the initial state of the game board. Also, detect when user wins, so after that we can print a win message and quit the game.
目标：在这一步中，我们将完成游戏。随机化游戏板的初始状态，同时检测玩家何时获胜，以便之后打印胜利信息并退出游戏。

We need to be careful about how we randomize our puzzle, because not every puzzle is solvable. For example, there is no way to solve this puzzle:
我们需要谨慎处理谜题的随机化，因为并非所有谜题都是可解的。例如，以下谜题就无法解开：

  1   2   3   4
  5   6   7   8
  9  10  11  12
 13  15  14
If we just blindly randomize the numbers in the puzzle, there is a chance that we will generate such an unsolvable puzzle. With a physical version of the puzzle, we’d randomize the puzzle by sliding tiles in random directions until the tiles were sufficiently mixed. The solution for such a randomized puzzle is to slide each tile in the opposite direction that it was slid to randomize it in the first place. Thus, randomizing puzzles this way always generates a solvable puzzle.
如果我们只是盲目地随机排列拼图中的数字，有可能会生成一个无解的拼图。对于实体版本的拼图，我们通常通过向随机方向滑动方块来打乱拼图，直到方块充分混合。这种随机化拼图的解法，就是将每个方块沿最初打乱时滑动的相反方向滑回原位。因此，用这种方式随机化拼图总能生成有解的拼图。

We can have our program randomize the board in the same way.
我们可以让程序以同样的方式随机化棋盘。

Once the user has solved the puzzle, the program should print "\n\nYou won!\n\n" and then exit normally.
一旦用户解开了谜题，程序应打印 "\n\nYou won!\n\n" 并正常退出。

Hide Tasks  隐藏任务

Add a randomize() member function to the Board class which randomizes the tiles in the game board. Pick a random direction and if the adjacent point is valid, then slide a tile in that direction. Doing this 1000 times should be sufficient to mix up the board.
向 Board 类添加一个 randomize() 成员函数，用于随机化游戏板上的方块。随机选择一个方向，如果相邻位置有效，则向该方向滑动一个方块。重复此操作 1000 次应足以打乱游戏板。
Implement operator== in Board class which will compare if tiles of two given boards are identical.
在 Board 类中实现 operator==，用于比较两个给定棋盘上的方块是否完全相同。
Add playerWon() member function to the Board class that will return true if the current game board is solved. You can use the operator== you implemented to compare the current game board against a solved game board. Remember that Board objects start in the solved state, so if you need a solved game board, just value initialize a Board object!
向 Board 类添加一个 playerWon() 成员函数，如果当前游戏棋盘已解决则返回 true。你可以使用已实现的 operator== 将当前游戏棋盘与已解决的棋盘进行比较。请记住， Board 对象初始状态即为已解决状态，因此如果需要已解决的棋盘，只需值初始化一个 Board 对象即可！
Update your main() function to integrate randomize() and playerWon().
更新你的 main() 函数，集成 randomize() 和 playerWon()。
Here is the full solution for our 15 puzzle game:
以下是我们的 15 解谜游戏的完整解决方案：

*/