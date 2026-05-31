/*
假设我们要编写一个使用标准扑克牌的卡牌游戏。为此，我们需要某种方式来代表这些牌以及牌组。让我们来构建这个功能。

We’ll use it in the next quiz question to actually implement a game.
我们将在下一个测验题中使用它来实际实现一个游戏。
*/
/*
A deck of cards has 52 unique cards (13 card ranks of 4 suits). Create enumerations for the card ranks (ace, 2, 3, 4, 5, 6, 7, 8, 9, 10, jack, queen, king) and suits (clubs, diamonds, hearts, spades).
一副扑克牌有 52 张独特的牌（4 种花色的 13 个牌面等级）。为牌面等级（A、2、3、4、5、6、7、8、9、10、J、Q、K）和花色（梅花、方块、红心、黑桃）创建枚举类型。
*/
// Because identifiers can't start with a number, we'll use a "rank_" prefix for these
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

// We'll also prefix these for consistency
// 花色
enum Suit
{
    suit_club,
    suit_diamond,
    suit_heart,
    suit_spade,

    max_suits
};
/*
每张卡牌将由一个名为 Card 的结构体表示，该结构体包含一个点数成员和一个花色成员。请创建该结构体，并将枚举类型移入其中。
*/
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
    // 牌面等级和花色
    Rank rank{};
    Suit suit{};
};
/*
Next, let’s add some useful functions to our Card struct. First, overload operator<< to print the card rank and suit as a 2-letter code (e.g. the jack of spades would print as JS). You can do that by completing the following function:
接下来，让我们为 Card 结构体添加一些有用的函数。首先，重载 operator<< 以将卡牌点数和花色打印为 2 字母代码（例如，黑桃 J 将打印为 JS）。你可以通过完成以下函数来实现：
*/
struct Card
{
    // Your other stuff here
    // 重载<<运算符
    friend std::ostream &operator<<(std::ostream &out, const Card &card)
    {
        out << // print your card rank and suit here
            return out;
    }
};
/*
Second, add a function that returns the value of the Card. Treat an ace as value 11. Finally, add a std::array of Rank and of Suit (named allRanks and allSuits respectively) so they can be iterated over. Because these are part of a struct (not a namespace), make them static so they are only instantiated once (not with each object).
第二，添加一个返回卡牌点数的函数，将 A 视为 11 点。最后，为 Rank 和 Suit 分别添加一个名为 allRanks 和 allSuits 的 std::array ，以便可以对其进行迭代。由于这些属于结构体（而非命名空间），请将其设为静态，以便仅实例化一次（而非每个对象都实例化）。
*/
#include <array>
#include <iostream>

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

int main()
{
    // Print one card
    Card card{Card::rank_5, Card::suit_heart};
    std::cout << card << '\n';

    // Print all cards
    // 打印所有牌
    for (auto suit : Card::allSuits)
        for (auto rank : Card::allRanks)
            std::cout << Card{rank, suit} << ' ';
    std::cout << '\n';

    return 0;
}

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

int main()
{
    // 创建一个牌组
    Deck deck{};
    std::cout << deck.dealCard() << ' ' << deck.dealCard() << ' ' << deck.dealCard() << '\n';
    // 洗牌;在打印
    deck.shuffle();
    std::cout << deck.dealCard() << ' ' << deck.dealCard() << ' ' << deck.dealCard() << '\n';

    return 0;
}