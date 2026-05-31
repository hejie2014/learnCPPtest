#include <iostream>

class Cents
{
private:
    int m_cents{};

public:
    Cents(int cents) : m_cents{cents} {}

    // add Cents + Cents using a friend function
    friend Cents operator+(const Cents &c1, const Cents &c2);

    int getCents() const { return m_cents; }
};

// note: this function is not a member function!
Cents operator+(const Cents &c1, const Cents &c2)
{
    // use the Cents constructor and operator+(int, int)
    // we can access m_cents directly because this is a friend function
    return c1.m_cents + c2.m_cents;
}

int main()
{
    Cents cents1{6};
    Cents cents2{8};
    Cents centsSum{cents1 + cents2};
    std::cout << "I have " << centsSum.getCents() << " cents.\n";

    return 0;
}

//

#include <iostream>

class Cents
{
private:
    int m_cents{};

public:
    explicit Cents(int cents) : m_cents{cents} {}

    // add Cents + Cents using a friend function
    // This function is not considered a member of the class, even though the definition is inside the class
    friend Cents operator+(const Cents &c1, const Cents &c2)
    {
        // use the Cents constructor and operator+(int, int)
        // we can access m_cents directly because this is a friend function
        return Cents{c1.m_cents + c2.m_cents};
    }

    int getCents() const { return m_cents; }
};

int main()
{
    Cents cents1{6};
    Cents cents2{8};
    Cents centsSum{cents1 + cents2};
    std::cout << "I have " << centsSum.getCents() << " cents.\n";

    return 0;
}
/*
test.cpp: In function 'Cents operator+(const Cents&, const Cents&)':
test.cpp:22:15: error: 'int Cents::m_cents' is private within this context
   22 |     return c1.m_cents + c2.m_cents;
      |               ^~~~~~~
test.cpp:6:9: note: declared private here
    6 |     int m_cents{};
      |         ^~~~~~~
test.cpp:22:15: note: field 'int Cents::m_cents' can be accessed via 'int Cents::getCents() const'
   22 |     return c1.m_cents + c2.m_cents;
      |               ^~~~~~~
      |               getCents()
test.cpp:22:28: error: 'int Cents::m_cents' is private within this context
   22 |     return c1.m_cents + c2.m_cents;
      |                            ^~~~~~~
test.cpp:6:9: note: declared private here
    6 |     int m_cents{};
      |         ^~~~~~~
test.cpp:22:28: note: field 'int Cents::m_cents' can be accessed via 'int Cents::getCents() const'
   22 |     return c1.m_cents + c2.m_cents;
      |                            ^~~~~~~
      |                            getCents()

*/