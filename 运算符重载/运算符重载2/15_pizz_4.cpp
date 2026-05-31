#include <array>    // 未直接使用，但可能被其它依赖间接需要
#include <cassert>  // 提供 assert 断言，用于调试
#include <iostream> // 输入输出流
#include <limits>   // 用于 std::numeric_limits 清除输入缓冲区
#include "Random.h" // 自定义随机数生成器，需提供 Random::get(min, max)

// 控制台输出空行的数量，让棋盘始终显示在控制台底部
// 如果你的棋盘没有沉底，可以增大这个值
constexpr int g_consoleLines{25};

// -------------------- Direction 类 --------------------
// 表示移动方向：上、下、左、右
class Direction
{
public:
    // 方向枚举
    enum Type
    {
        up,
        down,
        left,
        right,
        maxDirections, // 用于计数方向总数，随机方向时会用到
    };

    // 构造函数，用枚举值初始化方向
    Direction(Type type)
        : m_type(type)
    {
    }

    // 获取方向类型
    Type getType() const
    {
        return m_type;
    }

    // 一元负号运算符：返回相反方向
    // 例如：上.相反 -> 下；左.相反 -> 右
    Direction operator-() const
    {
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

        // 如果进入 default，说明出现了不支持的方向，调试中断
        assert(0 && "Unsupported direction was passed!");
        return Direction{up};
    }

    // 获取一个随机方向，用于打乱棋盘
    static Direction getRandomDirection()
    {
        // 在 [0, maxDirections-1] 范围内生成随机数，强制转换为 Type
        Type random{static_cast<Type>(Random::get(0, Type::maxDirections - 1))};
        return Direction{random};
    }

private:
    Type m_type{}; // 当前方向
};

// 输出方向名到流中（例如 "up", "left"）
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

// -------------------- Point 结构体 --------------------
// 表示棋盘上的坐标点 (x, y)
struct Point
{
    int x{};
    int y{};

    // 比较两个点是否相等
    friend bool operator==(Point p1, Point p2)
    {
        return p1.x == p2.x && p1.y == p2.y;
    }

    // 比较两个点是否不等
    friend bool operator!=(Point p1, Point p2)
    {
        return !(p1 == p2);
    }

    // 返回当前点沿着 dir 方向移动一步后的相邻点
    // 注意：这里没有进行边界检查，调用者需自行判断有效性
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
        return *this; // 实际不会执行到这里
    }
};

// -------------------- 用户输入处理命名空间 --------------------
namespace UserInput
{
    // 判断字符是否为有效的命令（w/a/s/d 移动，q 退出）
    bool isValidCommand(char ch)
    {
        return ch == 'w' || ch == 'a' || ch == 's' || ch == 'd' || ch == 'q';
    }

    // 忽略输入流中当前行剩余的所有字符（清除缓冲区）
    void ignoreLine()
    {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    // 从标准输入读取一个字符，并清除该行剩余内容
    char getCharacter()
    {
        char operation{};
        std::cin >> operation;
        ignoreLine(); // 忽略后续无关输入
        return operation;
    }

    // 循环获取用户输入，直到输入一个有效命令为止
    char getCommandFromUser()
    {
        char ch{};
        while (!isValidCommand(ch))
            ch = getCharacter();

        return ch;
    }

    // 将字符命令转换为对应的方向对象
    Direction charToDirection(char ch)
    {
        switch (ch)
        {
        case 'w':
            return Direction{Direction::up};
        case 's':
            return Direction{Direction::down};
        case 'a':
            return Direction{Direction::left};
        case 'd':
            return Direction{Direction::right};
        }

        assert(0 && "Unsupported direction was passed!");
        return Direction{Direction::up};
    }
};

// -------------------- Tile 类 --------------------
// 表示拼图中的一个方块，存储数字（0 表示空格）
class Tile
{
public:
    Tile() = default;
    explicit Tile(int number)
        : m_num(number)
    {
    }

    // 该方块是否为空格（数字为0）
    bool isEmpty() const
    {
        return m_num == 0;
    }

    // 获取方块上的数字
    int getNum() const { return m_num; }

private:
    int m_num{0}; // 0 表示空位，1~15 表示数字方块
};

// 输出一个 Tile 到流中，根据数字位数调整格式，保证对齐
std::ostream &operator<<(std::ostream &stream, Tile tile)
{
    if (tile.getNum() > 9) // 两位数（10~15）
        stream << " " << tile.getNum() << " ";
    else if (tile.getNum() > 0) // 一位数（1~9）
        stream << "  " << tile.getNum() << " ";
    else if (tile.getNum() == 0) // 空格
        stream << "    ";
    return stream;
}

// -------------------- Board 类 --------------------
// 管理 4x4 的棋盘，包括初始化、移动、随机化、显示等
class Board
{
public:
    Board() = default;

    // 打印指定行数的空行，用于将棋盘“推”到控制台底部显示
    static void printEmptyLines(int count)
    {
        for (int i = 0; i < count; ++i)
            std::cout << '\n';
    }

    // 重载输出运算符：先打印空行再输出整个棋盘
    friend std::ostream &operator<<(std::ostream &stream, const Board &board)
    {
        // 每次显示棋盘前打印足够空行，确保棋盘在窗口底部，
        // 因为控制台会自动滚动。
        for (int i = 0; i < g_consoleLines; ++i)
            std::cout << '\n';

        // 逐行输出每个 Tile
        for (int y = 0; y < s_size; ++y)
        {
            for (int x = 0; x < s_size; ++x)
                stream << board.m_tiles[y][x];
            stream << '\n';
        }

        return stream;
    }

    // 查找空方块（0）的位置，返回其坐标
    Point getEmptyTilePos() const
    {
        for (int y = 0; y < s_size; ++y)
            for (int x = 0; x < s_size; ++x)
                if (m_tiles[y][x].isEmpty())
                    return {x, y};

        // 正常情况下棋盘必须有空格，否则程序逻辑错误
        assert(0 && "There is no empty tile in the board!!!");
        return {-1, -1};
    }

    // 判断坐标是否在棋盘范围内
    static bool isValidTilePos(Point pt)
    {
        return (pt.x >= 0 && pt.x < s_size) && (pt.y >= 0 && pt.y < s_size);
    }

    // 交换两个位置的方块
    void swapTiles(Point pt1, Point pt2)
    {
        std::swap(m_tiles[pt1.y][pt1.x], m_tiles[pt2.y][pt2.x]);
    }

    // 比较两个棋盘是否完全相同（所有方块数字一致）
    friend bool operator==(const Board &f1, const Board &f2)
    {
        for (int y = 0; y < s_size; ++y)
            for (int x = 0; x < s_size; ++x)
                if (f1.m_tiles[y][x].getNum() != f2.m_tiles[y][x].getNum())
                    return false;

        return true;
    }

    // 尝试向指定方向移动方块
    // 参数 dir 是玩家想要移动的方向（即哪个方向的块要滑入空格）
    // 实际移动的是空格相反方向的相邻方块
    // 返回 true 表示移动成功，false 表示无法移动（边界外）
    bool moveTile(Direction dir)
    {
        Point emptyTile{getEmptyTilePos()}; // 空格位置
        // 空格的相邻点，取 dir 的反方向，即“要被移动的方块的位置”
        Point adj{emptyTile.getAdjacentPoint(-dir)};

        // 如果那个位置不在棋盘内，移动无效
        if (!isValidTilePos(adj))
            return false;

        // 交换空格和相邻方块，实现移动
        swapTiles(adj, emptyTile);
        return true;
    }

    // 判断玩家是否获胜（当前棋盘是否与目标棋盘完全一致）
    bool playerWon() const
    {
        static Board s_solved{};  // 静态局部变量，首次调用时生成已解棋盘，之后保持不变
        return s_solved == *this; // 玩家赢了即当前棋盘等于已解棋盘
    }

    // 随机打乱棋盘（从已解状态出发，模拟现实中的随机移动）
    // 这种方法保证生成的棋盘有解（因为每一步都是合法移动）
    void randomize()
    {
        // 进行 1000 次有效随机移动
        for (int i = 0; i < 1000;)
        {
            // 如果某次随机方向能成功移动，才算一次有效打乱
            if (moveTile(Direction::getRandomDirection()))
                ++i;
        }
    }

private:
    static const int s_size{4}; // 棋盘大小（4x4）
    // 棋盘数据，按顺序初始化：1~15，最后一个是空格（0）
    Tile m_tiles[s_size][s_size]{
        Tile{1}, Tile{2}, Tile{3}, Tile{4},
        Tile{5}, Tile{6}, Tile{7}, Tile{8},
        Tile{9}, Tile{10}, Tile{11}, Tile{12},
        Tile{13}, Tile{14}, Tile{15}, Tile{0}};
};

// -------------------- 主函数 --------------------
int main()
{
    Board board{};
    board.randomize();  // 随机打乱棋盘
    std::cout << board; // 显示初始棋盘

    // 游戏主循环，直到玩家获胜
    while (!board.playerWon())
    {
        char ch{UserInput::getCommandFromUser()}; // 获取有效命令

        // 如果输入 'q'，退出游戏
        if (ch == 'q')
        {
            std::cout << "\n\nBye!\n\n";
            return 0;
        }

        // 将命令字符转换为方向
        Direction dir{UserInput::charToDirection(ch)};

        // 尝试移动方块，移动成功则刷新显示
        bool userMoved{board.moveTile(dir)};
        if (userMoved)
            std::cout << board;
    }

    // 循环退出即代表玩家获胜
    std::cout << "\n\nYou won!\n\n";
    return 0;
}