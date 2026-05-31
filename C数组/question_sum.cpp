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
/*
a) Describe how you could modify the above program to handle the case where aces can be equal to 1 or 11.
a) 描述如何修改上述程序，以处理 A 牌可以等于 1 或 11 的情况。

It’s important to note that we’re only keeping track of the sum of the cards, not which specific cards the user has.
需要注意的是，我们只追踪牌的总和，而不记录用户具体拥有哪些牌。

Hide Solution  隐藏解答

One way would be to keep track of how many aces the player and the dealer got dealt (In the Player struct, as an integer). If either the player or dealer go over 21 and their ace counter is greater than zero, you can reduce their score by 10 (convert an ace from 11 points to 1 point) and decrement the ace counter. This can be done as many times as needed until the ace counter reaches zero.
一种方法是记录玩家和庄家各拿到了多少张 A（在 Player 结构体中，用一个整数来记录）。如果玩家或庄家的点数超过 21，且他们的 A 计数大于零，你可以将他们的分数减去 10（将一张 A 从 11 点转换为 1 点），并减少 A 计数。这一操作可以重复进行，直到 A 计数归零为止。

b) In actual blackjack, if the player and dealer have the same score (and the player has not gone bust), the result is a tie and neither wins. Describe how you’d modify the above program to account for this.
b) 在实际的二十一点游戏中，如果玩家和庄家分数相同（且玩家未爆牌），则结果为平局，双方均不获胜。请描述如何修改上述程序以处理这种情况。

Hide Solution  隐藏解答

Our version of playBlackjack() currently returns a bool indicating whether the player won or not. We’ll need to update this function to return three possibilities: Dealer win, Player win, tie. The best way to do this would be to define an enumeration for these three options, and have the function return the appropriate enumerator.
我们当前的 playBlackjack() 版本返回一个布尔值，表示玩家是否获胜。我们需要更新此函数，使其返回三种可能结果：庄家赢、玩家赢、平局。最佳做法是为这三种结果定义一个枚举类型，并让函数返回相应的枚举值。

c) Extra credit: implement the above two ideas into your blackjack game. Note that you will need to show the dealer’s initial card and the player’s initial two cards so they know whether they have an ace or not.
c) 附加题：将上述两个思路实现到你的二十一点游戏中。注意，你需要展示庄家的初始牌和玩家的初始两张牌，以便他们知道自己是否有 A。
*/
#include <algorithm> // for std::shuffle
#include <array>
#include <cassert>
#include <iostream>
#include "Random.h"

// 定义一个Settings命名空间；游戏设置
namespace Settings
{
    // Maximum score before losing.
    constexpr int bust{21};

    // Minium score that the dealer has to have.
    constexpr int dealerStopsAt{17};
}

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
class Player
{
private:
    //// 记录玩家分数
    int m_score{};
    // 记录玩家A的个数
    int m_ace11Count{0}; // how many aces worth 11 points the player has

public:
    // We'll use a function to add the card to the player's score
    // Since we now need to count aces
    // 将牌加入玩家分数；如果抽到牌为A，则将A的数量加1
    void addToScore(Card card)
    {
        m_score += card.value();
        if (card.rank == Card::rank_ace)
            ++m_ace11Count; // aces start at 11 points
        // 每次记录分数都判断一下；是否需要将A的点数减10，将A牌点数11--》1
        consumeAces();
    }

    // Decrease aceCount by 1 and
    // 如果玩家分数大于21，并且A数量大于0则将玩家点数减10
    void consumeAces()
    {
        // If the player would bust, see if we can switch aces from 11 points to 1
        while (m_score > Settings::bust && m_ace11Count > 0)
        {
            m_score -= 10;
            --m_ace11Count;
        }
    }
    // 获取玩家分数
    int score() { return m_score; }
};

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
        player.addToScore(card);
        // 提示玩家
        std::cout << "You were dealt " << card << ". You now have: " << player.score << '\n';
    }
    // 玩家分数大于21;爆牌
    if ((player.score()) > Settings::bust)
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
        dealer.addToScore(card);
        // 打印得到牌的信息
        std::cout << "The dealer flips a " << card << ".  They now have: " << dealer.score << '\n';
    }
    // 庄家分数大于21;提示爆牌
    if (dealer.score() > Settings::bust)
    {
        std::cout << "The dealer went bust!\n";
        return true;
    }

    return false;
}
// 定义输赢结果；枚举值
enum class GameResult
{
    playerWon,
    dealerWon,
    tie
};
// 随时判断玩家分数是否大于庄家分数；玩家与庄家的输赢
GameResult playBlackjack()
{
    // 创建一个牌组
    Deck deck{};
    // 洗牌
    deck.shuffle();

    // 创建一个庄家;并获取一张牌并记录分数
    Player dealer{};
    Card card1{deck.dealCard()};
    dealer.addToScore(card1);

    std::cout << "The dealer is showing: " << dealer.score << '\n';
    // 创建一个玩家;并获取两张牌并记录分数
    Player player{};
    Card card2{deck.dealCard()};
    Card card3{deck.dealCard()};
    player.addToScore(card2);
    player.addToScore(card3);

    std::cout << "You have score: " << player.score << '\n';

    // playerTurn(deck, player)；玩家回合；判断玩家是否爆牌；庄家赢
    if (playerTurn(deck, player))
        return GameResult::dealerWon;

    // 判断庄家是否爆牌；玩家赢
    if (dealerTurn(deck, dealer))
        return GameResult::playerWon;
    // 平局
    if (player.score() == dealer.score())
        return GameResult::tie;

    // 没有爆牌；判断玩家分数是否大于庄家分数
    return (player.score() > dealer.score() ? GameResult::playerWon : GameResult::dealerWon);
}
int main()
{ // 玩家视角
  // 根据函数返回值判断结果；提示玩家
    switch (playBlackjack())
    {
    case GameResult::playerWon:
        std::cout << "You win!\n";
        return 0;
    case GameResult::dealerWon:
        std::cout << "You lose!\n";
        return 0;
    case GameResult::tie:
        std::cout << "It's a tie.\n";
        return 0;
    }
    return 0;
}