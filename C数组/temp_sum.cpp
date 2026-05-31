#include <algorithm> // for std::shuffle
#include <array>
#include <cassert>
#include <iostream>
#include "Random.h" // 自定义头文件，提供 Random::mt（Mersenne Twister 随机引擎）

namespace Settings
{
    // 玩家爆牌（bust）的分数上限，超过 21 即为爆牌
    constexpr int bust{21};

    // 庄家必须停止要牌的最低分数（庄家分数 >= 17 时停牌）
    constexpr int dealerStopsAt{17};
}

// 一张扑克牌的结构体
struct Card
{
    // 点数枚举（Rank）
    enum Rank
    {
        rank_ace, // A
        rank_2,
        rank_3,
        rank_4,
        rank_5,
        rank_6,
        rank_7,
        rank_8,
        rank_9,
        rank_10,
        rank_jack,  // J
        rank_queen, // Q
        rank_king,  // K

        max_ranks // 用于获取总点数数量
    };

    // 花色枚举（Suit）
    enum Suit
    {
        suit_club,    // 梅花 ♣
        suit_diamond, // 方块 ♦
        suit_heart,   // 红心 ♥
        suit_spade,   // 黑桃 ♠

        max_suits
    };

    // 所有点数的编译期常量数组，方便遍历
    static constexpr std::array allRanks{rank_ace, rank_2, rank_3, rank_4,
                                         rank_5, rank_6, rank_7, rank_8,
                                         rank_9, rank_10, rank_jack,
                                         rank_queen, rank_king};
    // 所有花色的编译期常量数组
    static constexpr std::array allSuits{suit_club, suit_diamond,
                                         suit_heart, suit_spade};

    Rank rank{}; // 该张牌的点数
    Suit suit{}; // 该张牌的花色

    // 重载 << 运算符，用于输出扑克牌，格式如 "AS"（黑桃A）、"TH"（红心10）
    friend std::ostream &operator<<(std::ostream &out, const Card &card)
    {
        static constexpr std::array ranks{'A', '2', '3', '4', '5', '6', '7',
                                          '8', '9', 'T', 'J', 'Q', 'K'};
        static constexpr std::array suits{'C', 'D', 'H', 'S'};

        out << ranks[card.rank] << suits[card.suit];
        return out;
    }

    // 返回该牌在 21 点中的点数
    int value() const
    {
        // A 初始算作 11 点，2~10 按牌面，J/Q/K 均算 10 点
        static constexpr std::array rankValues{11, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                                               10, 10, 10};
        return rankValues[rank];
    }
};

// 一副牌（52 张）的类
class Deck
{
private:
    std::array<Card, 52> m_cards{}; // 固定大小的数组存放 52 张牌
    std::size_t m_nextCardIndex{0}; // 下一张要发的牌的索引

public:
    // 构造函数：按顺序生成所有花色和点数的组合
    Deck()
    {
        std::size_t count{0};
        for (auto suit : Card::allSuits)
            for (auto rank : Card::allRanks)
                m_cards[count++] = Card{rank, suit};
    }

    // 洗牌：随机重排所有牌，并将发牌索引归零
    void shuffle()
    {
        std::shuffle(m_cards.begin(), m_cards.end(), Random::mt);
        m_nextCardIndex = 0;
    }

    // 发一张牌：返回当前索引处的牌，并移动索引到下一张
    Card dealCard()
    {
        // 断言确保牌没有发完（一共 52 张，索引不能等于 52）
        assert(m_nextCardIndex != 52 && "Deck::dealCard ran out of cards");
        return m_cards[m_nextCardIndex++];
    }
};

// 玩家（或庄家）的类，只负责管理分数和 A 的点数调整
class Player
{
private:
    int m_score{};       // 当前总分
    int m_ace11Count{0}; // 当前有多少张 A 被当作 11 点使用

public:
    // 添加一张牌并更新分数
    void addToScore(Card card)
    {
        m_score += card.value(); // 先按默认值加（A 初始为 11）
        if (card.rank == Card::rank_ace)
            ++m_ace11Count; // 记录这张 A 是按 11 点算的
        consumeAces();      // 必要时将 A 从 11 点降为 1 点
    }

    // 如果总分超过 21 且还有按 11 点计算的 A，则将其改为 1 点（即总分 -10）
    void consumeAces()
    {
        while (m_score > Settings::bust && m_ace11Count > 0)
        {
            m_score -= 10;
            --m_ace11Count;
        }
    }

    int score() { return m_score; }
};

// 询问玩家是否要牌，返回 true（要牌）或 false（停牌）
bool playerWantsHit()
{
    while (true)
    {
        std::cout << "(h) to hit, or (s) to stand: ";

        char ch{};
        std::cin >> ch;

        switch (ch)
        {
        case 'h':
            return true;
        case 's':
            return false;
            // 其他输入会继续循环询问
        }
    }
}

// 玩家回合：只要未爆牌且玩家选择要牌，就继续发牌
// 返回 true 表示玩家爆牌，false 表示安全停牌
bool playerTurn(Deck &deck, Player &player)
{
    while (player.score() < Settings::bust && playerWantsHit())
    {
        Card card{deck.dealCard()};
        player.addToScore(card);

        std::cout << "You were dealt " << card << ". You now have: "
                  << player.score() << '\n';
    }

    if (player.score() > Settings::bust)
    {
        std::cout << "You went bust!\n";
        return true;
    }
    return false;
}

// 庄家回合：只要庄家分数小于 17 就继续要牌
// 返回 true 表示庄家爆牌，false 表示安全停牌
bool dealerTurn(Deck &deck, Player &dealer)
{
    while (dealer.score() < Settings::dealerStopsAt)
    {
        Card card{deck.dealCard()};
        dealer.addToScore(card);

        std::cout << "The dealer flips a " << card << ".  They now have: "
                  << dealer.score() << '\n';
    }

    if (dealer.score() > Settings::bust)
    {
        std::cout << "The dealer went bust!\n";
        return true;
    }
    return false;
}

// 游戏结果枚举
enum class GameResult
{
    playerWon,
    dealerWon,
    tie
};

// 进行一局 21 点游戏，返回游戏结果
GameResult playBlackjack()
{
    Deck deck{};    // 新建一副牌
    deck.shuffle(); // 洗牌

    // 庄家先拿一张牌
    Player dealer{};
    Card card1{deck.dealCard()};
    dealer.addToScore(card1);
    std::cout << "The dealer is showing " << card1 << " (" << dealer.score() << ")\n";

    // 玩家拿两张牌
    Player player{};
    Card card2{deck.dealCard()};
    Card card3{deck.dealCard()};
    player.addToScore(card2);
    player.addToScore(card3);
    std::cout << "You are showing " << card2 << ' ' << card3
              << " (" << player.score() << ")\n";

    // 玩家回合
    if (playerTurn(deck, player)) // 若玩家爆牌，庄家赢
        return GameResult::dealerWon;

    // 庄家回合
    if (dealerTurn(deck, dealer)) // 若庄家爆牌，玩家赢
        return GameResult::playerWon;

    // 都没爆牌，比较分数
    if (player.score() == dealer.score())
        return GameResult::tie;

    return (player.score() > dealer.score() ? GameResult::playerWon
                                            : GameResult::dealerWon);
}

int main()
{
    // 进行一局游戏并根据结果输出对应信息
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