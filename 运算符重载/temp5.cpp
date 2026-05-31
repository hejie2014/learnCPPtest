class Digit
{
private:
    int m_digit{};

public:
    Digit(int digit = 0)
        : m_digit{digit}
    {
    }

    Digit &operator++(); // prefix has no parameter
    Digit &operator--(); // prefix has no parameter

    Digit operator++(int); // postfix has an int parameter
    Digit operator--(int); // postfix has an int parameter

    friend std::ostream &operator<<(std::ostream &out, const Digit &d);
};

// No parameter means this is prefix operator++
Digit &Digit::operator++()
{
    // If our number is already at 9, wrap around to 0
    if (m_digit == 9)
        m_digit = 0;
    // otherwise just increment to next number
    else
        ++m_digit;

    return *this;
}

// No parameter means this is prefix operator--
Digit &Digit::operator--()
{
    // If our number is already at 0, wrap around to 9
    if (m_digit == 0)
        m_digit = 9;
    // otherwise just decrement to next number
    else
        --m_digit;

    return *this;
}

// int parameter means this is postfix operator++
Digit Digit::operator++(int)
{
    // Create a temporary variable with our current digit
    Digit temp{*this};

    // Use prefix operator to increment this digit
    ++(*this); // apply operator

    // return temporary result
    return temp; // return saved state
}

// int parameter means this is postfix operator--
Digit Digit::operator--(int)
{
    // Create a temporary variable with our current digit
    Digit temp{*this};

    // Use prefix operator to decrement this digit
    --(*this); // apply operator

    // return temporary result
    return temp; // return saved state
}

std::ostream &operator<<(std::ostream &out, const Digit &d)
{
    out << d.m_digit;
    return out;
}

int main()
{
    Digit digit{5};

    std::cout << digit;
    std::cout << ++digit; // calls Digit::operator++();
    std::cout << digit++; // calls Digit::operator++(int);
    std::cout << digit;
    std::cout << --digit; // calls Digit::operator--();
    std::cout << digit--; // calls Digit::operator--(int);
    std::cout << digit;

    return 0;
}
/*
There are a few interesting things going on here. First, note that we’ve distinguished the prefix from the postfix operators by providing an integer dummy parameter on the postfix version. Second, because the dummy parameter is not used in the function implementation, we have not even given it a name. This tells the compiler to treat this variable as a placeholder, which means it won’t warn us that we declared a variable but never used it.
这里有几个有趣的地方。首先，注意我们通过在后缀版本中提供一个整型哑元参数来区分前缀运算符和后缀运算符。其次，由于该哑元参数在函数实现中并未使用，我们甚至没有给它命名。这告诉编译器将该变量视为占位符，从而避免因声明了变量却未使用而发出警告。

Third, note that the prefix and postfix operators do the same job -- they both increment or decrement the object. The difference between the two is in the value they return. The overloaded prefix operators return the object after it has been incremented or decremented. Consequently, overloading these is fairly straightforward. We simply increment or decrement our member variables, and then return *this.
第三，注意前缀和后缀运算符执行相同的任务——它们都递增或递减对象。两者的区别在于它们返回的值。重载后的前缀运算符返回递增或递减后的对象。因此，重载这些运算符相当直接：我们只需递增或递减成员变量，然后返回 *this。

The postfix operators, on the other hand, need to return the state of the object before it is incremented or decremented. This leads to a bit of a conundrum -- if we increment or decrement the object, we won’t be able to return the state of the object before it was incremented or decremented. On the other hand, if we return the state of the object before we increment or decrement it, the increment or decrement will never be called.
而后缀运算符则需返回对象在递增或递减前的状态。这便引发了一个难题——若我们对对象执行递增或递减操作，就无法返回其操作前的状态；反之，若先返回对象操作前的状态，则递增或递减操作将永远不会被执行。

The typical way this problem is solved is to use a temporary variable that holds the value of the object before it is incremented or decremented. Then the object itself can be incremented or decremented. And finally, the temporary variable is returned to the caller. In this way, the caller receives a copy of the object before it was incremented or decremented, but the object itself is incremented or decremented. Note that this means the return value of the overloaded operator must be a non-reference, because we can’t return a reference to a local variable that will be destroyed when the function exits. Also note that this means the postfix operators are typically less efficient than the prefix operators because of the added overhead of instantiating a temporary variable and returning by value instead of reference.
解决这个问题的典型方法是使用一个临时变量，该变量保存对象在递增或递减之前的值。然后对对象本身进行递增或递减操作。最后，将临时变量返回给调用者。这样，调用者会收到对象在递增或递减之前的副本，而对象本身则完成了递增或递减。需要注意的是，这意味着重载运算符的返回值必须是非引用类型，因为我们不能返回一个在函数退出时会被销毁的局部变量的引用。同时也要注意，由于需要实例化临时变量并通过值传递而非引用返回，后缀运算符通常比前缀运算符效率更低。

Finally, note that we’ve written the post-increment and post-decrement in such a way that it calls the pre-increment and pre-decrement to do most of the work. This cuts down on duplicate code, and makes our class easier to modify in the future.
最后，请注意我们编写后置递增和后置递减的方式，是通过调用前置递增和前置递减来完成大部分工作。这减少了重复代码，并使我们的类在未来更易于修改。
*/