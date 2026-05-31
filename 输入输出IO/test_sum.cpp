/*
This is line 1
This is line 2
This is line 3
This is line 4
*/

#include <fstream>
#include <iostream>
#include <string>

int main()
{
    std::ifstream inf{"Sample.txt"};

    // If we couldn't open the input file stream for reading
    if (!inf)
    {
        // Print an error and exit
        std::cerr << "Uh oh, Sample.txt could not be opened for reading!\n";
        return 1;
    }

    inf.seekg(0, std::ios::end); // move to end of file
    std::cout << inf.tellg() << '\n';

    std::string strData;
    inf.seekg(0);
    inf.seekg(5); // move to 5th character
    // Get the rest of the line and print it, moving to line 2
    std::getline(inf, strData);
    std::cout << strData << '\n';

    inf.seekg(8, std::ios::cur); // move 8 more bytes into file
    // Get rest of the line and print it
    std::getline(inf, strData);
    std::cout << strData << '\n';

    inf.seekg(-14, std::ios::end); // move 14 bytes before end of file
    // Get rest of the line and print it
    std::getline(inf, strData); // undefined behavior
    std::cout << strData << '\n';

    return 0;
}
/*
is line 1
ne 2
This is line 4
*/