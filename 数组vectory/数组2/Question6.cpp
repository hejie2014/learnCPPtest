#include <iostream>
#include <vector>
#include "Random.h"

namespace WordList
{
    // Define your list of words here
    // 首先定义一个名为 WordList 的命名空间。初始单词列表为："mystery"、"broccoli"、"account"、"almost"、"spaghetti"、"opinion"、"beautiful"、"distance"、"luggage"
    std::vector<std::string_view> words{"mystery", "broccoli", "account", "almost", "spaghetti", "opinion", "beautiful", "distance", "luggage"};

    // 获取一个随机单词:Random::get<std::size_t>(0, words.size()-1)生成一个随机数，然后使用这个随机数来获取单词列表中的单词
    std::string_view getRandomWord()
    {
        return words[Random::get<std::size_t>(0, words.size() - 1)];
    }
}

int main()
{
    std::cout << "Welcome to C++man (a variant of Hangman)\n";
    std::cout << "To win: guess the word.  To lose: run out of pluses.\n";
    // 调用函数WordList::getRandomWord()
    std::cout << "The word is: " << WordList::getRandomWord();

    return 0;
}
/*
> Step #2  > 步骤 #2

As we develop complex programs, we want to work incrementally, adding one or two things at a time and then making sure they work. What makes sense to add next?
在开发复杂程序时，我们希望逐步推进，每次添加一两个功能，然后确保它们能正常工作。接下来添加什么内容比较合理？

Goals:  目标：

Be able to draw the basic state of the game, showing the word as underscores.
能够绘制游戏的基本状态，将单词显示为下划线。
Accept a letter of input from the user, with basic error validation.
接受用户输入的字母，并进行基本的错误验证。
In this step, we will not yet keep track of which letters the user has entered.
在这一步中，我们暂时不会记录用户输入了哪些字母。

Here is the sample output from this step:
以下是此步骤的示例输出：

Welcome to C++man (a variant of Hangman)
To win: guess the word.  To lose: run out of pluses.

The word: ________
Enter your next letter: %
That wasn't a valid input.  Try again.
Enter your next letter: a
You entered: a
*/
#include <iostream>
#include <string_view>
#include <vector>
#include "Random.h"

namespace WordList
{
    // Define your list of words here
    std::vector<std::string_view> words{"mystery", "broccoli", "account", "almost", "spaghetti", "opinion", "beautiful", "distance", "luggage"};

    std::string_view getRandomWord()
    {
        return words[Random::get<std::size_t>(0, words.size() - 1)];
    }
}
// 创建一个名为 Session 的类;用于存储游戏会话中需要管理的所有数据
class Session
{
private:
    // Game session data
    std::string_view m_word{WordList::getRandomWord()};

public:
    // 获取单词
    std::string_view getWord() const { return m_word; }
};
// 根据单词的数量创建一个下划线
void draw(const Session &s)
{
    std::cout << '\n';

    std::cout << "The word: ";
    for ([[maybe_unused]] auto c : s.getWord()) // step through each letter of word
    {
        std::cout << '_';
    }

    std::cout << '\n';
}

char getGuess()
{
    while (true)
    {
        std::cout << "Enter your next letter: ";
        // 获取用户输入的字母
        char c{};
        std::cin >> c;

        // If user did something bad, try again
        // 如果用户做了一些错误，请重新尝试
        if (!std::cin)
        {
            // Fix it
            std::cin.clear();
            std::cout << "That wasn't a valid input.  Try again.\n";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        // 获取输入同样需要，清除任何多余的输入
        // Clear out any extraneous input
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        // If the user entered an invalid char, try again
        // 判断用户输入的字母是否有效
        if (c < 'a' || c > 'z')
        {
            std::cout << "That wasn't a valid input.  Try again.\n";
            continue;
        }

        return c;
    }
}

int main()
{
    std::cout << "Welcome to C++man (a variant of Hangman)\n";
    std::cout << "To win: guess the word.  To lose: run out of pluses.\n";

    Session s{};

    draw(s);
    char c{getGuess()};
    std::cout << "You guessed: " << c << '\n';

    return 0;
}
/*
Now that we can display some game state and get input from the user, let’s integrate that user input into the game.
现在我们已经能够显示游戏状态并获取用户输入，接下来让我们将这些用户输入整合到游戏中。

Goals:  目标：

Keep track of which letters the user has guessed.
记录用户已猜测过的字母。
Display correctly guessed letters.
显示正确猜测的字母。
Implement a basic game loop.
实现一个基础的游戏循环。
Tasks:  任务：

Update the Session class to track which letters have been guessed so far.
更新会话类，以追踪到目前为止已猜过的字母。
Modify the game state function to display both underscores and correctly guessed letters.
修改游戏状态函数，使其同时显示下划线和已猜对的字母。
Update the input routine to reject letters that have already been guessed.
更新输入程序，拒绝已猜过的字母。
Write a loop that executes 6 times before quitting (so we can test the above).
编写一个循环，在退出前执行 6 次（以便测试上述功能）。
In this step, we will not tell the user whether the letter they guessed is in the word (but we will show it as part of the game state display).
在此步骤中，我们不会告知用户所猜字母是否在单词中（但会将其显示为游戏状态的一部分）。

The tricky part of this step is deciding how to store information on which letters the user has guessed. There are several different viable ways to do this. A hint: there are a fixed number of letters, and you’re going to be doing this a lot.
此步骤的难点在于决定如何存储用户已猜过的字母信息。有几种不同的可行方法。提示：字母数量是固定的，且此操作会频繁执行。
Hint: It’s easier and faster to use a bool for each letter than it is to keep a list of letters and have to search that list to determine whether a letter exists.
提示：为每个字母使用 bool 比维护一个字母列表并搜索该列表以判断字母是否存在更简单、更快捷。

Hint: It is okay to use std::vector<bool> here since we won’t be using any of the other functionality of the standard library.
提示：在这里使用 std::vector<bool> 是可以的，因为我们不会用到标准库的其他任何功能。

Hint: You can convert a letter into an array index via (letter % 32)-1. This works with both lower case and upper case letters.
提示：你可以通过 (letter % 32)-1 将字母转换为数组索引。此方法适用于小写和大写字母。
Here’s sample output for this step:
以下是此步骤的示例输出：

Welcome to C++man (a variant of Hangman)
To win: guess the word.  To lose: run out of pluses.

The word: ________
Enter your next letter: a

The word: ____a___
Enter your next letter: a
You already guessed that.  Try again.
Enter your next letter: b

The word: ____a___
Enter your next letter: c

The word: ____a___
Enter your next letter: d

The word: d___a___
Enter your next letter: e

The word: d___a__e
Enter your next letter: f

The word: d___a__e
Enter your next letter: g

*/
#include <iostream>
#include <string_view>
#include <vector>
#include "Random.h"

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
    // 使用bool数组来保存已猜过的字母；每次用户输入后；就将对应的位置设置为true
    // 打印信息时根据bool数组来判断
    std::vector<bool> m_letterGuessed{std::vector<bool>(26)};

    // 获取字母对应的索引
    std::size_t toIndex(char c) const { return static_cast<std::size_t>((c % 32) - 1); }

public:
    // 获取单词
    std::string_view getWord() const { return m_word; }
    // m_letterGuessed[toIndex(c)];根据索引判断字母是否已猜过
    // 对原单词的每个字母；查找对应索引的布尔值；判断用户输入的字母是否已猜过
    bool isLetterGuessed(char c) const { return m_letterGuessed[toIndex(c)]; }
    // 设置字母已猜过
    void setLetterGuessed(char c) { m_letterGuessed[toIndex(c)] = true; }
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
            std::cin.clear();
            std::cout << "That wasn't a valid input.  Try again.\n";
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

int main()
{
    std::cout << "Welcome to C++man (a variant of Hangman)\n";
    std::cout << "To win: guess the word.  To lose: run out of pluses.\n";

    Session s{};

    int count{6};
    while (--count)
    {
        draw(s);
        char c{getGuess(s)};
        s.setLetterGuessed(c);
    }

    // Draw the final state of the game
    draw(s);

    return 0;
}

/*
Goal: Finish the game.  目标：完成游戏。

Tasks:  任务：

Add in display of total wrong guesses left
添加剩余错误猜测次数的显示
Add in display of incorrect letters guessed
添加已猜错字母的显示
Add in win/loss condition and win/loss text.
添加胜负条件及胜负提示文字。
*/
