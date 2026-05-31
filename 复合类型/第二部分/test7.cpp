#include <iostream>
#include <string>

const std::string &getProgramName() // will return a const reference
{
    const std::string programName{"Calculator"};

    return programName;
}

int main()
{
    std::string name{getProgramName()};                    // makes a copy of a dangling reference
    std::cout << "This program is named " << name << '\n'; // undefined behavior

    return 0;
}
/*
test7.cpp: In function 'const std::string& getProgramName()':
test7.cpp:8:12: warning: reference to local variable 'programName' returned [-Wreturn-local-addr]
    8 |     return programName;
      |            ^~~~~~~~~~~
test7.cpp:6:23: note: declared here
    6 |     const std::string programName{"Calculator"};
*/