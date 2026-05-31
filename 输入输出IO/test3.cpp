#include <iostream>
#include <fstream>
#include <string>

using std::string, std::string_view;

int main()
{
    std::fstream ioFile{"sample.txt", std::ios::app | std::ios::in | std::ios::out};
    std::ofstream oFile{"output_File.txt"};

    if (!ioFile)
    {
        std::cerr << "File could not be written to...";
        return 1;
    }

    string fileBuffer{};
    if (!std::getline(ioFile, fileBuffer)) // if file is empty
    {
        ioFile.clear();
        ioFile << "Line 1\n";
        ioFile << "Line 2\n";
    }

    // not really optimal since we are filling a buffer and not doing anything with it
    fileBuffer.clear();
    ioFile.seekp(0);
    std::uint64_t lineCounter{0};
    while (std::getline(ioFile, fileBuffer))
        ++lineCounter;

    // append double the lines of ioFile
    ioFile.clear();
    for (uint64_t i{lineCounter}; i < (lineCounter * 2); i++)
    {
        ioFile << "Line " << i + 1 << '\n';
    }

    // output ioFile contents to oFile
    ioFile.seekp(0);
    fileBuffer.clear();
    while (std::getline(ioFile, fileBuffer))
    {
        oFile << fileBuffer << '\n';
    }

    return 0;
}