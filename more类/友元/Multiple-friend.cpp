#include <iostream>

//  这是对 class Humidity 的前向声明。类的前向声明与函数的前向声明作用相同——它们告诉编译器某个标识符将在稍后定义。但与函数不同，类没有返回类型或参数，因此类的前向声明始终只是 class ClassName （除非它们是类模板）。
class Humidity; // forward declaration of Humidity

class Temperature
{
private:
    int m_temp{0};

public:
    explicit Temperature(int temp) : m_temp{temp} {}

    friend void printWeather(const Temperature &temperature, const Humidity &humidity); // forward declaration needed for this line
};

class Humidity
{
private:
    int m_humidity{0};

public:
    explicit Humidity(int humidity) : m_humidity{humidity} {}

    friend void printWeather(const Temperature &temperature, const Humidity &humidity);
};

void printWeather(const Temperature &temperature, const Humidity &humidity)
{
    std::cout << "The temperature is " << temperature.m_temp << " and the humidity is " << humidity.m_humidity << '\n';
}

int main()
{
    Humidity hum{10};
    Temperature temp{12};

    printWeather(temp, hum);
    /*
    关于这个例子，有三点值得注意。首先，由于 printWeather() 同时平等地使用 Humidity 和 Temperature ，将其设为其中任何一个类的成员函数都不太合理。使用非成员函数效果更好。其次，因为 printWeather() 是 Humidity 和 Temperature 的友元函数，它可以访问这两个类对象的私有数据。最后，请注意示例顶部的这一行：
    class Humidity;
           这是对 class Humidity 的前向声明。类的前向声明与函数的前向声明作用相同——它们告诉编译器某个标识符将在稍后定义。但与函数不同，类没有返回类型或参数，因此类的前向声明始终只是 class ClassName （除非它们是类模板）。

           如果没有这行代码，编译器在解析 Temperature 内部的友元声明时会提示它不知道 Humidity 是什么。

    */
    return 0;
}