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

    // Compare two boards to see if they are equal
    // 比较两个棋盘是否相等
    friend bool operator==(const Board &f1, const Board &f2)
    {
        for (int y = 0; y < s_size; ++y)
            for (int x = 0; x < s_size; ++x)
                // 如果任意一个方块不相等，则提前返回 false
                if (f1.m_tiles[y][x].getNum() != f2.m_tiles[y][x].getNum())
                    return false;

        return true;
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
    bool playerWon() const
    {
        // 比较当前棋盘和已解决棋盘是否相等
        // Board s_solved{};生成一个已解决棋盘
        static Board s_solved{}; // generate a solved board
        // 判断当前棋盘是否和已解决棋盘相等
        return s_solved == *this; // player wins if current board == solved board
    }

    /**
     * 随机打乱拼图函数
     * 通过随机移动空格1000次来打乱拼图
     * 这种模拟真实随机移动的方法可以确保拼图可解
     */
    void randomize()
    {
        // Move empty tile randomly 1000 times
        // (just like you would do in real life)
        for (int i = 0; i < 1000;)
        {
            // If we are able to successfully move a tile, count this
            // getRandomDirection() 返回一个随机方向; moveTile() 根据方向移动空格；
            if (moveTile(Direction::getRandomDirection()))
                ++i;
        }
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
    board.randomize();
    std::cout << board;

    while (!board.playerWon())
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

        bool userMoved{board.moveTile(dir)};
        if (userMoved)
            std::cout << board;
    }

    std::cout << "\n\nYou won!\n\n";
    return 0;
}