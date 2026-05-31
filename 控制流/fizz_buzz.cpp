// h/t to reader Waldo for suggesting this quiz
#include <iostream>

void fizzbuzz(int count)
{
    for (int i{1}; i <= count; ++i)
    {
        if (i % 3 == 0 && i % 5 == 0)
        {
            std::cout << "fizzbuzz\n";
        }
        else if (i % 3 == 0)
        {
            std::cout << "fizz\n";
        }
        else if (i % 5 == 0)
        {
            std::cout << "buzz\n";
        }
        else
        {
            std::cout << i << '\n';
        }
    } // end for loop
}

int main()
{
    fizzbuzz(15);

    return 0;
}

// h/t to reader Waldo for suggesting this quiz
#include <iostream>

void fizzbuzz(int count)
{
    for (int i{1}; i <= count; ++i)
    {
        bool printed{false};
        if (i % 3 == 0)
        {
            std::cout << "fizz";
            printed = true;
        }
        if (i % 5 == 0)
        {
            std::cout << "buzz";
            printed = true;
        }
        if (i % 7 == 0)
        {
            std::cout << "pop";
            printed = true;
        }

        if (!printed)
            std::cout << i;

        std::cout << '\n';
    } // end for loop
}

int main()
{
    fizzbuzz(150);

    return 0;
}