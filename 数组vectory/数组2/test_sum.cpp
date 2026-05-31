#include <iostream>
#include <string_view>
#include <vector>
#include "Random.h" // 自定义随机数工具（提供 Random::get(min, max) 函数）

// ============================================================================
// 游戏设置
// ============================================================================
namespace Settings
{
    // 玩家允许猜错的次数（即"上吊小人"的身体部分数量）
    constexpr int wrongGuessesAllowed{6};
}

// ============================================================================
// 单词列表（游戏数据）
// ============================================================================
namespace WordList
{
    // 用 vector 存储候选单词
    // 使用 string_view 而非 string，避免了不必要的字符串拷贝，效率更高
    std::vector<std::string_view> words{
        "mystery", "broccoli", "account", "almost", "spaghetti",
        "opinion", "beautiful", "distance", "luggage"};

    /**
     * 从单词列表中随机选择一个单词
     *
     * @return  随机选中的单词的 string_view（指向 words 中某个字符串字面量）
     *
     * 说明：words.size() 返回元素个数，所以有效索引范围是 [0, size()-1]
     * Random::get 会生成该范围内的随机数
     */
    std::string_view getRandomWord()
    {
        return words[Random::get<std::size_t>(0, words.size() - 1)];
    }
}

// ============================================================================
// 游戏会话（核心逻辑）
// ============================================================================
class Session
{
private:
    // -------------------- 游戏状态数据 --------------------

    // 本轮要猜的目标单词（初始化时随机选择）
    std::string_view m_word{WordList::getRandomWord()};

    // 剩余的猜错次数（初始值为允许的最大错误数）
    int m_wrongGuessesLeft{Settings::wrongGuessesAllowed};

    // 字母猜测追踪器
    // 使用 vector<bool> 存储 26 个字母（a-z）的猜测状态
    // 索引 0 对应 'a'，索引 1 对应 'b'，...，索引 25 对应 'z'
    // true 表示该字母已被猜过，false 表示尚未猜测
    std::vector<bool> m_letterGuessed{std::vector<bool>(26)};

    /**
     * 将字符转换为字母猜测追踪器的索引
     *
     * @param c  要转换的字符（预期是小写字母 a-z）
     * @return   对应的索引值（0-25）
     *
     * 转换原理（巧妙的位运算技巧）：
     * - 字符在 ASCII/UTF-8 中的数值：'a'=97, 'b'=98, ..., 'z'=122
     * - 97 的二进制：110 0001
     * - 32 的二进制：010 0000
     * - c % 32 的结果（取低5位）：'a'→1, 'b'→2, ..., 'z'→26
     * - 再减 1 得到：0, 1, ..., 25
     *
     * 注意：这个方法依赖小写字母的编码特性
     * - 对 'a'-'z' 有效，假设输入已验证为小写字母
     * - 也可写作 (c - 'a')，更直观但本质相同
     */
    std::size_t toIndex(char c) const
    {
        return static_cast<std::size_t>((c % 32) - 1);
    }

public:
    // -------------------- 访问器（Getter） --------------------

    /** 获取目标单词（只读） */
    std::string_view getWord() const { return m_word; }

    /** 获取剩余猜错次数 */
    int wrongGuessesLeft() const { return m_wrongGuessesLeft; }

    // -------------------- 修改器（Setter / Mutator） --------------------

    /** 减少一次猜错机会（猜错时调用） */
    void removeGuess() { --m_wrongGuessesLeft; }

    /** 标记某个字母已被猜测过 */
    void setLetterGuessed(char c) { m_letterGuessed[toIndex(c)] = true; }

    // -------------------- 查询函数 --------------------

    /**
     * 检查某个字母是否已被猜测过
     *
     * @param c  要检查的字母
     * @return   true 表示已猜过，false 表示未猜过
     */
    bool isLetterGuessed(char c) const { return m_letterGuessed[toIndex(c)]; }

    /**
     * 检查某个字母是否在目标单词中
     *
     * @param c  要检查的字母
     * @return   true 表示单词中包含该字母，false 表示不包含
     *
     * 实现：遍历单词的每个字符，逐一比较
     * 注意：c 是小写字母，单词中的字符也全部是小写（可安全比较）
     */
    bool isLetterInWord(char c) const
    {
        for (auto ch : m_word) // 使用范围 for 遍历单词的每个字符
        {
            if (ch == c)
                return true; // 找到匹配，立即返回
        }
        return false; // 遍历完毕都没找到
    }

    /**
     * 判断玩家是否已经获胜
     *
     * 获胜条件：目标单词中的所有字母都已被猜过
     *
     * @return   true 表示获胜，false 表示尚未获胜
     */
    bool won()
    {
        for (auto c : m_word) // 遍历单词的每个字母
        {
            if (!isLetterGuessed(c)) // 如果有任何一个字母还没被猜过
                return false;        // 尚未获胜
        }
        return true; // 所有字母都被猜过了，获胜！
    }
};

// ============================================================================
// 游戏界面显示
// ============================================================================

/**
 * 绘制当前游戏状态
 *
 * 显示内容包括：
 * 1. 单词的当前猜测进度（已猜中字母显示，未猜中显示 _）
 * 2. 剩余的猜错次数（用 + 号表示）
 * 3. 已猜错（不在单词中）的字母列表
 *
 * 输出示例：
 * The word: _ y _ _ _ _ y   Wrong guesses: ++++ab
 * （目标单词是 mystery，已猜过 y，猜错了 a 和 b，还剩 4 次机会）
 */
void draw(const Session &s)
{
    std::cout << '\n';

    // ---------- 第一部分：显示单词猜测进度 ----------
    std::cout << "The word: ";
    for (auto c : s.getWord()) // 遍历目标单词的每个字母
    {
        if (s.isLetterGuessed(c))
            std::cout << c; // 已猜中 → 显示字母
        else
            std::cout << '_'; // 未猜中 → 显示下划线
    }

    // ---------- 第二部分：显示剩余猜错次数 ----------
    std::cout << "   Wrong guesses: ";
    for (int i = 0; i < s.wrongGuessesLeft(); ++i)
        std::cout << '+'; // 每个 + 代表一次剩余机会
    // 示例：还剩 4 次 → "++++"

    // ---------- 第三部分：显示已猜错的字母 ----------
    // 遍历整个字母表 a-z
    for (char c = 'a'; c <= 'z'; ++c)
    {
        // 如果该字母已被猜过，但不在单词中 → 是猜错的字母
        if (s.isLetterGuessed(c) && !s.isLetterInWord(c))
            std::cout << c; // 显示这个猜错的字母
    }
    // 示例：猜错了 a 和 b → 显示 "ab"

    std::cout << '\n';
}

// ============================================================================
// 用户输入处理
// ============================================================================

/**
 * 获取玩家的下一个猜测字母
 *
 * 包含完整的输入验证：
 * 1. 检查输入流是否正常（处理 Ctrl+D、非字符输入等）
 * 2. 检查字符是否在 a-z 范围内
 * 3. 检查字母是否已被猜测过
 *
 * 如果输入无效，会提示用户重新输入，直到获得有效猜测
 *
 * @param s  当前游戏会话（用于检查字母是否已被猜过）
 * @return   玩家输入的有效小写字母
 */
char getGuess(const Session &s)
{
    while (true) // 循环直到获得有效输入
    {
        std::cout << "Enter your next letter: ";

        char c{};
        std::cin >> c;

        // ---------- 验证 1：输入流状态 ----------
        // 处理输入失败情况（如 EOF、类型不匹配等）
        if (!std::cin)
        {
            std::cin.clear(); // 清除错误标志
            std::cout << "That wasn't a valid input.  Try again.\n";
            // 忽略输入缓冲区中的剩余字符（直到换行符）
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue; // 重新开始循环
        }

        // 清除输入缓冲区中多余的字符（防止一次性输入多个字符）
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        // ---------- 验证 2：字符范围 ----------
        // 确保输入的是小写字母 a-z
        if (c < 'a' || c > 'z')
        {
            std::cout << "That wasn't a valid input.  Try again.\n";
            continue;
        }

        // ---------- 验证 3：是否已猜过 ----------
        if (s.isLetterGuessed(c))
        {
            std::cout << "You already guessed that.  Try again.\n";
            continue;
        }

        // 所有验证通过，返回有效的猜测字母
        return c;
    }
}

// ============================================================================
// 游戏逻辑处理
// ============================================================================

/**
 * 处理玩家的猜测
 *
 * 1. 标记该字母已被猜测
 * 2. 检查字母是否在单词中
 *    - 在单词中：提示正确
 *    - 不在单词中：提示错误，减少一次猜错机会
 *
 * @param s  游戏会话（将被修改）
 * @param c  玩家猜测的字母
 */
void handleGuess(Session &s, char c)
{
    s.setLetterGuessed(c); // 首先标记该字母已被猜测

    if (s.isLetterInWord(c))
    {
        std::cout << "Yes, '" << c << "' is in the word!\n";
        return; // 猜对了，不扣减机会
    }

    // 猜错了
    std::cout << "No, '" << c << "' is not in the word!\n";
    s.removeGuess(); // 扣减一次猜错机会
}

// ============================================================================
// 主程序入口
// ============================================================================
int main()
{
    // ---------- 游戏欢迎信息 ----------
    std::cout << "Welcome to C++man (a variant of Hangman)\n";
    std::cout << "To win: guess the word.  To lose: run out of pluses.\n";

    // ---------- 创建游戏会话 ----------
    // Session 构造时会自动随机选择一个单词
    Session s{};

    // ---------- 主游戏循环 ----------
    // 循环条件：还有猜错机会 且 尚未获胜
    // 当任一条件不满足时退出循环
    while (s.wrongGuessesLeft() && !s.won())
    {
        draw(s);             // 显示当前游戏状态
        char c{getGuess(s)}; // 获取玩家的有效猜测
        handleGuess(s, c);   // 处理猜测结果
    }

    // ---------- 显示最终结果 ----------
    draw(s); // 最后一次绘制（显示完整单词或最终状态）

    if (!s.wrongGuessesLeft())
        std::cout << "You lost!  The word was: " << s.getWord() << '\n';
    else
        std::cout << "You won!\n";

    return 0;
}