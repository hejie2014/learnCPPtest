#define DSTRCT19
#ifdef DSTRCT19
using size = std::size_t;
using view = std::string_view;
using str = std::string;
using bit = std::bitset<8>;
#define CLEAR std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
#define FLUSH std::cout.flush();
#define FUCK std::system("cls");
#define WAIT std::this_thread::sleep_for(std::chrono::seconds(1));

class Time
{
private:
    using clock = std::chrono::steady_clock;
    using second = std::chrono::duration<double, std::ratio<1>>;
    using time = std::chrono::time_point<clock>;
    time ti{clock::now()};

public:
    void Resetter()
    {
        ti = clock::now();
    }
    double Timer() const
    {
        time tf{clock::now()};
        return std::chrono::duration_cast<second>(tf - ti).count();
    }
};

class Enemy
{
private:
    str name{};
    int HP{};
    int DEF{};
    int ATK{};

public:
    Enemy(str a, int b, int c, int d) : name{a}, HP{b}, DEF{c}, ATK{d}
    {
        std::cout << "...You've encountered " << name << "!\n";
    }
    struct Show
    {
        str name;
        int HP;
        int DEF;
        int ATK;
    };
    Show Receiver(Enemy &x) const
    {
        return Show{x.name, x.HP, x.DEF, x.ATK};
    }
    void Subtractor(int x)
    {
        HP -= x;
    }
};

class Player
{
private:
    int *status{nullptr};
    str name{};
    Time time;
    int level{};
    int point{};
    str *unknown = new str[static_cast<size>(5)]{"HP", "ATK", "DEF", "MP", "EXP"};

public:
    Player() : status{Setter()}, name{Namer()}, level{}, point{}
    {
        std::cout << "\nPlayer '" << name << "' has been newly created!\n";
        time.Resetter();
    }
    ~Player()
    {
        if (status[0] < 1)
        {
            std::cout << "'" << name << "' has been dead..\n"
                      << '\n';
            delete[] status;
            std::cout << "Your '" << name << "' survived for " << time.Timer() << "sec.\n";
        }
        else
        {
            std::cout << "END.\n";
            delete[] status;
            std::exit(0);
        }
    }
    struct Show_1
    {
        int HP;
        int ATK;
        int DEF;
    };
    // Give HP value
    Show_1 Receiver_1()
    {
        return Show_1{status[0], status[1], status[2]};
    }
    void Subtractor_1(int x)
    {
        status[0] -= x;
    }
    str Giver()
    {
        return name;
    }
    // Player's Name
    str Namer()
    {
        str name{};
        std::cout << "Name: ";
        FLUSH;
        std::getline(std::cin, name);
        return name;
    }
    // Initial Status
    int *Setter()
    { // HP  ATK DEF  MP EXP
        status = new int[static_cast<size>(5)]{300, 15, 5, 100, 0};
        return status;
    }
    void Viewer()
    {
        for (size i{}; i < 5; ++i)
        {
            std::cout << unknown[i] << ": " << status[i] << "\n";
        }
    }
    // Level Up
    void Raiser()
    {
        if (status[4] == 100)
        {
            std::cout << "Player " << name << "'s level: " << level << " -> " << ++level << "!\a\n";
            status[0] += 20;
            status[1] += 5;
            status[2] += 1;
            status[4] = 0;
            point = 10;
        }
        else
        {
        }
    }
    // Stat Modifier
    void Modifier()
    {
        while (point > 0)
        {
            int select{};
            std::cout << "\nStat to Level up: " << '\n';
            std::cout << "[1] HP: " << status[0] << '\n';
            std::cout << "[2] ATK: " << status[1] << '\n';
            std::cout << "[3] DEF: " << status[2] << '\n';
            std::cin >> select;

            if (std::cin.fail())
            {
                FUCK;
                std::cout << "Invalid selection\n";
                std::cin.clear();
                CLEAR;
                continue;
            }
            switch (select)
            {
            case 1:
                status[0] += point;
                point = 0;
                break;
            case 2:
                status[1] += point;
                point = 0;
                break;
            case 3:
                status[2] += point;
                point = 0;
                break;
            default:
                FUCK;
                std::cout << "Invalid selection.\n";
            }
        }
        FUCK;
        std::cout << "\nCurrent status: " << '\n';
        this->Viewer();
    }
};

int main()
{
    Player player1{};
    str name{player1.Giver()};
    std::cout << '\n';

    Enemy mob1{"Zombie", 1000, 1, 125};
    Enemy::Show mob1info;
    Player::Show_1 play1info;

    while (true)
    {
        mob1info = mob1.Receiver(mob1);
        play1info = player1.Receiver_1();

        if (mob1info.HP <= 0 || play1info.HP <= 0)
        {
            break;
        }

        int playerDamage = play1info.ATK - mob1info.DEF;
        if (playerDamage < 1)
            playerDamage = 1;

        std::cout << "\nPlayer '" << name << "' attacked the " << mob1info.name << "!\n";
        std::cout << mob1info.name << " [" << mob1info.HP - playerDamage << "/" << 1000 << "]\n";
        mob1.Subtractor(playerDamage);
        WAIT;

        mob1info = mob1.Receiver(mob1);
        if (mob1info.HP <= 0)
        {
            std::cout << "\n"
                      << mob1info.name << " has been defeated!\n";
            break;
        }
        int mobDamage = mob1info.ATK - play1info.DEF;
        if (mobDamage < 1)
            mobDamage = 1;
        std::cout << "\n"
                  << mob1info.name << " attacked Player '" << name << "'!\n";
        std::cout << name << " [" << std::max(0, (play1info.HP - mobDamage)) << "/" << 300 << "]\n";
        player1.Subtractor_1(mobDamage);
        WAIT;
    }
}
#endif