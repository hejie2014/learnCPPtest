#include <iostream>
#include <string_view>
#include <vector>
#include "Random.h"

// 错误检测\Random.h
namespace Settings
{
    // 错误次数
    constexpr int wrongGuessesAllowed{6};
}
namespace WordList
{
    // Define your list of words here
    std::vector<std::string_view> words{"mystery", "broccoli", "account", "almost", "spaghetti", "opinion", "beautiful", "distance", "luggage"};

    std::string_view getRandomWord()
    {
        return words[Random::get<std::size_t>(0, words.size() - 1)];
    }
}

class Session
{
private:
    // Game session data
    std::string_view m_word{WordList::getRandomWord()};
    int m_wrongGuessesLeft{Settings::wrongGuessesAllowed};
    // 使用bool数组来保存已猜过的字母；每次用户输入后；就将对应的位置设置为true
    // 打印信息时根据bool数组来判断
    std::vector<bool> m_letterGuessed{std::vector<bool>(26)};

    // 获取字母对应的索引
    std::size_t toIndex(char c) const { return static_cast<std::size_t>((c % 32) - 1); }

public:
    // 获取单词
    std::string_view getWord() const { return m_word; }
    // 获取错误次数
    int wrongGuessesLeft() const { return m_wrongGuessesLeft; }
    // 减少错误次数
    void removeGuess() { --m_wrongGuessesLeft; }

    // m_letterGuessed[toIndex(c)];根据索引判断字母是否已猜过
    // 对原单词的每个字母；查找对应索引的布尔值；判断用户输入的字母是否已猜过
    bool isLetterGuessed(char c) const { return m_letterGuessed[toIndex(c)]; }
    // 设置字母已猜过
    void setLetterGuessed(char c) { m_letterGuessed[toIndex(c)] = true; }
    // 判断用户输入的字母是否在单词中
    bool isLetterInWord(char c) const
    {
        for (auto ch : m_word) // step through each letter of word
        {
            if (ch == c)
                return true;
        }

        return false;
    }
    // 判断用户是否猜完单词
    bool won()
    {
        for (auto c : m_word) // step through each letter of word
        {
            if (!isLetterGuessed(c))
                return false;
        }
        // 只有所有的字母都猜过(也就是对应的单词索引数据都为true)，则返回true
        return true;
    }
};

void draw(const Session &s)
{
    std::cout << '\n';

    std::cout << "The word: ";
    // 对原单词的每个字母；查找对应索引的布尔值；判断用户输入的字母是否已猜过
    // 已经猜过的字母，则打印该字母
    for (auto c : s.getWord()) // step through each letter of word
    {
        if (s.isLetterGuessed(c))
            std::cout << c;
        else
            std::cout << '_';
    }
    // 根据剩余次数；打印对应的 “ + ”；提示用户剩余次数
    std::cout << "   Wrong guesses: ";
    for (int i = 0; i < s.wrongGuessesLeft(); ++i)
        std::cout << '+';

    // 显示用户输入的字母但该字符在单词中不存在
    for (char c = 'a'; c <= 'z'; ++c)
        // 进行遍历a-z；如果该字符用户输入过；但不在单词中，则打印该字母；提示用户输入的错误字母
        if (s.isLetterGuessed(c) && !s.isLetterInWord(c))
            std::cout << c;
    std::cout << '\n';
}

char getGuess(const Session &s)
{
    while (true)
    {
        std::cout << "Enter your next letter: ";
        // 获取用户输入的字母
        char c{};
        std::cin >> c;

        // If user did something bad, try again
        // 处理非法输入
        if (!std::cin)
        {
            // Fix it
            // 修复输入
            std::cin.clear();
            std::cout << "That wasn't a valid input.  Try again.\n";
            // 清空缓冲区
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        // Clear out any extraneous input
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        // If the user entered an invalid char, try again
        // 判断用户输入的字母是否合法
        if (c < 'a' || c > 'z')
        {
            std::cout << "That wasn't a valid input.  Try again.\n";
            continue;
        }

        // If the letter was already guessed, try again
        // 判断用户输入的字母是否已猜过
        if (s.isLetterGuessed(c))
        {
            std::cout << "You already guessed that.  Try again.\n";
            continue;
        }

        // If we got here, this must be a valid guess
        return c;
    }
}

// 处理用户输入;并输出相关信息
void handleGuess(Session &s, char c)
{
    // 将用户输入的字母标记已猜过；也就是设为true;
    s.setLetterGuessed(c);
    // 判断用户输入的字母是否在单词中
    if (s.isLetterInWord(c))
    {
        std::cout << "Yes, '" << c << "' is in the word!\n";
        return;
    }

    std::cout << "No, '" << c << "' is not in the word!\n";
    // 减少用户输入的次数
    s.removeGuess();
}

int main()
{
    std::cout << "Welcome to C++man (a variant of Hangman)\n";
    std::cout << "To win: guess the word.  To lose: run out of pluses.\n";
    // 创建游戏会话
    Session s{};
    // 循环进行游戏;当还有剩余次数并且所有的字母并未猜中时，继续游戏
    while (s.wrongGuessesLeft() && !s.won())
    {
        // 绘制游戏状态
        draw(s);
        // 获取用户输入的字母
        char c{getGuess(s)};
        // 处理用户输入
        handleGuess(s, c);
    }

    // Draw the final state of the game
    // 绘制最终游戏状态
    draw(s);
    // 根据剩余次数并且所有字母未猜中判断输赢
    // 可能出现最后一次猜中单词；但剩余次数已用完；所以需要判断没有剩余次数并且所有字母并未猜中
    /*
   最后一次猜测同时"猜中最后一个字母"又"用完次数"handleGuess 的逻辑是互斥的：
   猜中字母不会调用 removeGuess()
1.猜错字母不会让 won() 变成 true
2.所以 wrongGuessesLeft 变成 0 和 won() 变成 true 这两种情况永远不会在同一轮发生。
但代码中的写法 if (!s.wrongGuessesLeft()) 配合循环的 && 短路求值，以及 handleGuess 中猜中/猜错的互斥逻辑，保证了玩家永远不可能在猜中最后一个字母的同时用完最后一次机会。

一句话：猜中不扣次数，扣次数必是猜错，所以 "赢" 和 "输" 的条件互斥，不会误判。
    */
    if (!s.wrongGuessesLeft() && !s.won())
        std::cout << "You lost!  The word was: " << s.getWord() << '\n';
    else
        std::cout << "You won!\n";

    return 0;
}
