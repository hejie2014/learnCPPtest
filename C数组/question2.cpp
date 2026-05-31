/*
Next, let’s create our deck of cards. Create a class named Deck that contains a std::array of Cards. You can assume a deck is 52 Cards.
接下来，让我们创建一副牌。创建一个名为 Deck 的类，其中包含一个 std::array 的 Cards。你可以假设一副牌有 52 张 Cards。

The Deck should have three functions:
牌组应包含三个函数：

First, the default constructor should initialize the array of cards. You can use a ranged-for loop similar to the one in the main() function of the prior example to traverse through all the suits and ranks.
首先，默认构造函数应初始化卡片数组。你可以使用类似之前示例中 main()函数里的范围 for 循环来遍历所有花色和点数。

Second, add a dealCard() function that returns the next card in the Deck by value. Since std::array is a fixed-size array, think about how you will keep track of where the next card is. This function should assert out if it is called when the Deck has gone through all the cards.
第二，添加一个按值返回牌组中下一张牌的 dealCard() 函数。由于 std::array 是固定大小的数组，请思考如何追踪下一张牌的位置。如果该函数在牌组已发完所有牌时被调用，应触发断言。

Third, write a shuffle() member function that shuffles the deck. To make this easy, we will enlist the help of std::shuffle:
第三，编写一个用于洗牌的 shuffle() 成员函数。为简化操作，我们将借助 std::shuffle 的帮助：
#include <algorithm> // for std::shuffle
#include "Random.h"  // for Random::mt

    // Put this line in your shuffle function to shuffle m_cards using the Random::mt Mersenne Twister
    // This will rearrange all the Cards in the deck randomly
    std::shuffle(m_cards.begin(), m_cards.end(), Random::mt);
*/
/*
好了，现在让我们用 Card 和 Deck 来实现简化版的黑杰克游戏！如果你还不熟悉黑杰克规则，维基百科上关于黑杰克的词条有相关概述。

Here are the rules for our version of Blackjack:
以下是本版本黑杰克的规则：

The dealer gets one card to start (in real life, the dealer gets two, but one is face down so it doesn’t matter at this point).
庄家先拿一张牌（在实际游戏中，庄家会拿两张，但其中一张是暗牌，所以此时不影响局面）。
The player gets two cards to start.
玩家初始获得两张牌。
The player goes first.  玩家先行动。
A player can repeatedly “hit” or “stand”.
玩家可以反复选择“要牌”或“停牌”。
If the player “stands”, their turn is over, and their score is calculated based on the cards they have been dealt.
如果玩家选择“停牌”，则其回合结束，并根据已获得的牌计算分数。
If the player “hits”, they get another card and the value of that card is added to their total score.
如果玩家选择“要牌”，则会获得一张新牌，该牌的点数将累加到总分中。
An ace normally counts as a 1 or an 11 (whichever is better for the total score). For simplicity, we’ll count it as an 11 here.
A 牌通常计为 1 点或 11 点（以对总分更有利的为准）。为简化起见，此处我们将其计为 11 点。
If the player goes over a score of 21, they bust and lose immediately.
如果玩家总分超过 21 点，则视为爆牌并立即输掉比赛。
When the player is done, it is the dealer’s turn.
当玩家完成后，轮到庄家行动。
The dealer repeatedly draws until they reach a score of 17 or more, at which point they must stop drawing.
庄家会持续抽牌，直到分数达到 17 分或以上，此时必须停止抽牌。
If the dealer goes over a score of 21, they bust and the player wins immediately.
如果庄家分数超过 21 分，则爆牌，玩家立即获胜。
Otherwise, if the player has a higher score than the dealer, the player wins. Otherwise, the player loses (we’ll consider ties as dealer wins for simplicity).
否则，如果玩家的分数高于庄家，则玩家获胜。否则玩家失败（为简化起见，平局视为庄家获胜）。
In our simplified version of Blackjack, we’re not going to keep track of which specific cards the player and the dealer have been dealt. We’ll only track the sum of the values of the cards they have been dealt for the player and dealer. This keeps things simpler.
在我们简化版的二十一点游戏中，我们不会追踪玩家和庄家具体拿到了哪些牌，只会记录他们手牌的总点数。这样能让事情更简单。

Start with the code you wrote in the prior quiz (or use our reference solution).
从你在上一轮小测验中编写的代码开始（或使用我们的参考解决方案）。
*/

/*
Create a struct named Player that will represent a participant in our game (either the dealer or the player). Since in this game we only care about a player’s score, this struct only needs one member.
创建一个名为 Player 的结构体，用于表示游戏中的参与者（庄家或玩家）。由于在本游戏中我们只关心玩家的分数，该结构体只需包含一个成员。

Write a function that will (eventually) play a round of Blackjack. For now, this function should draw one randomized card for the dealer and two randomized cards for the player. It should return a bool value indicating who has the greater score.
编写一个函数，该函数最终将进行一局二十一点游戏。目前，该函数应为庄家抽取一张随机牌，为玩家抽取两张随机牌。函数应返回一个布尔值，指示谁的分数更高。


*/
#include <algorithm> // for std::shuffle
#include <array>
#include <cassert>
#include <iostream>
#include "Random.h"

struct Card
{
    enum Rank
    {
        rank_ace,
        rank_2,
        rank_3,
        rank_4,
        rank_5,
        rank_6,
        rank_7,
        rank_8,
        rank_9,
        rank_10,
        rank_jack,
        rank_queen,
        rank_king,

        max_ranks
    };

    enum Suit
    {
        suit_club,
        suit_diamond,
        suit_heart,
        suit_spade,

        max_suits
    };

    // These need to be static so they are only created once per program, not once per Card
    // 定义一个数组，用于存储枚举值（也就是下标）；以便可以进行for循环
    // 双层循环，用于生成所有牌
    static constexpr std::array allRanks{rank_ace, rank_2, rank_3, rank_4, rank_5, rank_6, rank_7, rank_8, rank_9, rank_10, rank_jack, rank_queen, rank_king};
    // 梅花、方块、红心、黑桃
    static constexpr std::array allSuits{suit_club, suit_diamond, suit_heart, suit_spade};
    // 牌面等级和花色
    Rank rank{};
    Suit suit{};
    // 重载<<运算符；根据枚举值，将牌面等级和花色打印字母代码
    friend std::ostream &operator<<(std::ostream &out, const Card &card)
    { // 请将其设为静态，以便仅实例化一次（而非每个对象都实例化）
        static constexpr std::array ranks{'A', '2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K'};
        static constexpr std::array suits{'C', 'D', 'H', 'S'};

        out << ranks[card.rank] << suits[card.suit];
        return out;
    }
    // 添加一个返回卡牌点数的函数，将 A 视为 11 点
    int value() const
    {
        static constexpr std::array rankValues{11, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10};
        return rankValues[rank];
    }
};

class Deck
{
private:
    // 牌组;52张牌; 元素是Card结构体
    std::array<Card, 52> m_cards{};
    // 下一张牌
    std::size_t m_nextCardIndex{0};

public:
    // 构造函数
    Deck()
    { // 打印所有牌
        std::size_t count{0};
        for (auto suit : Card::allSuits)
            for (auto rank : Card::allRanks)
                m_cards[count++] = Card{rank, suit};
    }
    // 洗牌;并重置索引
    void shuffle()
    {
        std::shuffle(m_cards.begin(), m_cards.end(), Random::mt);
        m_nextCardIndex = 0;
    }
    // 获取下一张牌；记得索引加1；返回一个结构体
    Card dealCard()
    {
        assert(m_nextCardIndex != 52 && "Deck::dealCard ran out of cards");
        return m_cards[m_nextCardIndex++];
    }
};

// 记录玩家分数
struct Player
{
    int score{};
};
// 随时判断玩家分数是否大于庄家分数
bool playBlackjack()
{
    // 创建一个牌组
    Deck deck{};
    // 洗牌
    deck.shuffle();
    // 创建一个庄家;并获取一张牌并记录分数
    Player dealer{deck.dealCard().value()};

    std::cout << "The dealer is showing: " << dealer.score << '\n';
    // 创建一个玩家;并获取两张牌并记录分数
    Player player{deck.dealCard().value() + deck.dealCard().value()};

    std::cout << "You have score: " << player.score << '\n';
    // 判断玩家分数是否大于庄家分数
    return (player.score > dealer.score);
}
int main()
{
    // 根据函数返回值判断结果；提示玩家
    if (playBlackjack())
    {
        std::cout << "You win!\n";
    }
    else
    {
        std::cout << "You lose!\n";
    }

    return 0;
}
/*
Add a Settings namespace that contains two constants: the value above which the player busts, and the value where the dealer must stop drawing cards.
添加一个 Settings 命名空间，其中包含两个常量：玩家爆牌的上限值，以及庄家必须停止抽牌的值。

Add the logic that handles the dealer’s turn. The dealer will draw cards until they hit 17, then they must stop. If they bust, the player wins.
添加处理庄家回合的逻辑。庄家会持续抽牌直到点数达到 17 点，之后必须停牌。如果庄家爆牌，则玩家获胜。
The dealer is showing: 8
You have score: 9
The dealer flips a 4D.  They now have: 12
The dealer flips a JS.  They now have: 22
The dealer went bust!
You win!
The dealer is showing: 6
You have score: 13
The dealer flips a 3D.  They now have: 9
The dealer flips a 3H.  They now have: 12
The dealer flips a 9S.  They now have: 21
You lose!
The dealer is showing: 7
You have score: 21
The dealer flips a JC.  They now have: 17
You win!
Show Solution  查看解答
*/

#include <algorithm> // for std::shuffle
#include <array>
#include <cassert>
#include <iostream>
#include "Random.h"

struct Card
{
    enum Rank
    {
        rank_ace,
        rank_2,
        rank_3,
        rank_4,
        rank_5,
        rank_6,
        rank_7,
        rank_8,
        rank_9,
        rank_10,
        rank_jack,
        rank_queen,
        rank_king,

        max_ranks
    };

    enum Suit
    {
        suit_club,
        suit_diamond,
        suit_heart,
        suit_spade,

        max_suits
    };

    // These need to be static so they are only created once per program, not once per Card
    // 定义一个数组，用于存储枚举值（也就是下标）；以便可以进行for循环
    // 双层循环，用于生成所有牌
    static constexpr std::array allRanks{rank_ace, rank_2, rank_3, rank_4, rank_5, rank_6, rank_7, rank_8, rank_9, rank_10, rank_jack, rank_queen, rank_king};
    // 梅花、方块、红心、黑桃
    static constexpr std::array allSuits{suit_club, suit_diamond, suit_heart, suit_spade};
    // 牌面等级和花色
    Rank rank{};
    Suit suit{};
    // 重载<<运算符；根据枚举值，将牌面等级和花色打印字母代码
    friend std::ostream &operator<<(std::ostream &out, const Card &card)
    { // 请将其设为静态，以便仅实例化一次（而非每个对象都实例化）
        static constexpr std::array ranks{'A', '2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K'};
        static constexpr std::array suits{'C', 'D', 'H', 'S'};

        out << ranks[card.rank] << suits[card.suit];
        return out;
    }
    // 添加一个返回卡牌点数的函数，将 A 视为 11 点
    int value() const
    {
        static constexpr std::array rankValues{11, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10};
        return rankValues[rank];
    }
};

class Deck
{
private:
    // 牌组;52张牌; 元素是Card结构体
    std::array<Card, 52> m_cards{};
    // 下一张牌
    std::size_t m_nextCardIndex{0};

public:
    // 构造函数
    Deck()
    { // 打印所有牌
        std::size_t count{0};
        for (auto suit : Card::allSuits)
            for (auto rank : Card::allRanks)
                m_cards[count++] = Card{rank, suit};
    }
    // 洗牌;并重置索引
    void shuffle()
    {
        std::shuffle(m_cards.begin(), m_cards.end(), Random::mt);
        m_nextCardIndex = 0;
    }
    // 获取下一张牌；记得索引加1；返回一个结构体
    Card dealCard()
    {
        assert(m_nextCardIndex != 52 && "Deck::dealCard ran out of cards");
        return m_cards[m_nextCardIndex++];
    }
};

// 记录玩家分数
struct Player
{
    int score{};
};
// 定义一个Settings命名空间；游戏设置
namespace Settings
{
    // Maximum score before losing.
    constexpr int bust{21};

    // Minium score that the dealer has to have.
    constexpr int dealerStopsAt{17};
}

// 获取玩家输入；判断是否要牌还是停牌
bool playerWantsHit()
{
    while (true)
    {
        std::cout << "(h) to hit, or (s) to stand: ";
        // 获取玩家输入
        char ch{};
        std::cin >> ch;
        // 判断输入
        switch (ch)
        {
        case 'h':
            return true;
        case 's':
            return false;
        }
    }
}
// 添加玩家回合的逻辑；返回true；玩家失败
// Returns true if the player went bust. False otherwise.
bool playerTurn(Deck &deck, Player &player)
{
    // 小于21并且玩家要牌
    while (player.score < Settings::bust && playerWantsHit())
    {
        // 获取一张牌
        Card card{deck.dealCard()};
        // 添加分数
        player.score += card.value();
        // 提示玩家
        std::cout << "You were dealt " << card << ". You now have: " << player.score << '\n';
    }
    // 玩家分数大于21;爆牌
    if (player.score > Settings::bust)
    {
        std::cout << "You went bust!\n";
        return true;
    }

    return false;
}

// Returns true if the dealer went bust. False otherwise.
// 玩家与庄家进行游戏；要牌与停牌；返回true；庄家失败
bool dealerTurn(Deck &deck, Player &dealer)
{
    // 添加处理庄家回合的逻辑。庄家会持续抽牌直到点数达到 17 点，之后必须停牌。如果庄家爆牌，则玩家获胜
    while (dealer.score < Settings::dealerStopsAt)
    {
        // deck.dealCard() 获取一张牌
        Card card{deck.dealCard()};
        // 记录分数
        dealer.score += card.value();
        // 打印得到牌的信息
        std::cout << "The dealer flips a " << card << ".  They now have: " << dealer.score << '\n';
    }
    // 庄家分数大于21;提示爆牌
    if (dealer.score > Settings::bust)
    {
        std::cout << "The dealer went bust!\n";
        return true;
    }

    return false;
}

// 随时判断玩家分数是否大于庄家分数；玩家与庄家的输赢
bool playBlackjack()
{
    // 创建一个牌组
    Deck deck{};
    // 洗牌
    deck.shuffle();
    // 创建一个庄家;并获取一张牌并记录分数
    Player dealer{deck.dealCard().value()};

    std::cout << "The dealer is showing: " << dealer.score << '\n';
    // 创建一个玩家;并获取两张牌并记录分数
    Player player{deck.dealCard().value() + deck.dealCard().value()};

    std::cout << "You have score: " << player.score << '\n';
    // playerTurn(deck, player)；玩家回合；判断玩家是否爆牌；庄家赢
    if (playerTurn(deck, player))
        return false;

    // 判断庄家是否爆牌；玩家赢
    if (dealerTurn(deck, dealer))
        return true;

    // 没有爆牌；判断玩家分数是否大于庄家分数
    return (player.score > dealer.score);
}
int main()
{ // 玩家视角
  // 根据函数返回值判断结果；提示玩家
    if (playBlackjack())
    {
        std::cout << "You win!\n";
    }
    else
    {
        std::cout << "You lose!\n";
    }

    return 0;
}