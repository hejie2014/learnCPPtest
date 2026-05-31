#include <iostream>

const int &returnByConstReference()
{
    return 5; // returns const reference to temporary object
}

int main()
{
    //  const int &ref{returnByConstReference()};
    // 需要引用一个对象，而不是一个临时值，因此会导致未定义行为
    const int &ref = returnByConstReference();
    std::cout << ref; // undefined behavior
                      /*
                      test3.cpp: In function 'const int& returnByConstReference()':
                      test3.cpp:5:12: warning: returning reference to temporary [-Wreturn-local-addr]
                          5 |     return 5; // returns const reference to temporary object
                      */
    return 0;
}