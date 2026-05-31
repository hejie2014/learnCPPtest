
#include <cstdint>
#include <iostream>
#include <limits>
void ignoreLine();
bool clearFailedExtraction();
std::int16_t getInt()
{
    while (true) // Loop until user enters a valid input
    {
        std::cout << "Enter a decimal number: ";
        std::int16_t x{};
        std::cin >> x;
        // 如果提取失败，clearFailedExtraction() 会处理错误并返回 true，我们在这种情况下会显示错误消息并继续循环以重新尝试输入。
        if (clearFailedExtraction())
        {
            std::cout << "Oops, that input is invalid.  Please try again.\n";
            continue;
        }

        ignoreLine(); // Remove any extraneous input
        return x;     // Return the value we extracted
    }
}
int main()

{
    std::cout << "Enter a number between -32768 and 32767: ";
    std::int16_t x{getInt()}; // x is 16 bits, holds from -32768 to 32767
    std::cout << "Enter another number between -32768 and 32767: ";
    std::int16_t y{getInt()}; // y is 16 bits, holds from -32768 to 32767

    std::cout << "The sum is: " << x + y << '\n';
    return 0;
}
/*
Enter a decimal number: 4000000
Oops, that input is invalid.  Please try again.
Enter a decimal number: 40000
Oops, that input is invalid.  Please try again.
Enter a decimal number: 345
Enter another number between -32768 and 32767: Enter a decimal number: 30000000
Oops, that input is invalid.  Please try again.
Enter a decimal number: 3435
The sum is: 3780
*/
// int main()
// {
//     std::int16_t x{}; // x is 16 bits, holds from -32768 to 32767
//     std::cout << "Enter a number between -32768 and 32767: ";
//     std::cin >> x;
//     clearFailedExtraction();
//     std::int16_t y{}; // y is 16 bits, holds from -32768 to 32767
//     std::cout << "Enter another number between -32768 and 32767: ";
//     std::cin >> y;

//     std::cout << "The sum is: " << x + y << '\n';
//     return 0;
//     /*
//     Enter a number between -32768 and 32767: 40000
//     Enter another number between -32768 and 32767: The sum is: 32767
//     */
// }
// returns true if extraction failed, false otherwise
void ignoreLine()
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
bool clearFailedExtraction()
{
    // Check for failed extraction
    if (!std::cin) // If the previous extraction failed
    {
        if (std::cin.eof()) // If the stream was closed
        {
            std::exit(0); // Shut down the program now
        }

        // Let's handle the failure
        std::cin.clear(); // Put us back in 'normal' operation mode
        ignoreLine();     // And remove the bad input

        return true;
    }

    return false;
}