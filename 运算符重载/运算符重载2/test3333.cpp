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