#include <iostream>
#include <cmath>
//  定义一个全局变量；重力加速度
namespace Constants
{
    constexpr double gravity{9.8};
}
// 获取用户输入
// Gets tower height from user and returns it
double getTowerHeight()
{
    std::cout << "Enter the height of the tower in meters: ";
    double towerHeight{};
    std::cin >> towerHeight;
    return towerHeight;
}
// 计算球的高度
// Returns the current ball height after "seconds" seconds
// note: this function could be constexpr, but we haven't covered constexpr functions yet
double calculateBallHeight(double towerHeight, int seconds)
{
    // Using formula: s = (u * t) + (a * t^2) / 2
    // here u (initial velocity) = 0, so (u * t) = 0
    const double fallDistance{Constants::gravity * (seconds * seconds) / 2.0};
    const double ballHeight{towerHeight - fallDistance};
    // 处理小于0的情况
    if (ballHeight < 0.0)
        return 0.0;

    return ballHeight;
}
// 打印信息
// Prints ball height above ground
void printBallHeight(double ballHeight, int seconds)
{
    if (ballHeight > 0.0)
        std::cout << "At " << seconds << " seconds, the ball is at height: " << ballHeight << " meters\n";
    else
        std::cout << "At " << seconds << " seconds, the ball is on the ground.\n";
}

// Calculates the current ball height and then prints it
// This is a helper function to make it easier to do this
// 将计算与打印的功能组合在一起
double calculateAndPrintBallHeight(double towerHeight, int seconds)
{
    const double ballHeight{calculateBallHeight(towerHeight, seconds)};
    printBallHeight(ballHeight, seconds);

    return ballHeight;
}
double ballTime(double towerHeight)
{
    return std::sqrt((2.0 * towerHeight) / Constants::gravity);
}

int main()
{
    const double towerHeight{getTowerHeight()};

    int seconds{0};
    while (calculateAndPrintBallHeight(towerHeight, seconds) > 0.0)
    {
        ++seconds;
    }
    std::cout << "At " << ballTime(towerHeight) << " seconds, the ball is on the ground.\n";
    return 0;
}
/*
At 0 seconds, the ball is at height: 100 meters
At 1 seconds, the ball is at height: 95.1 meters
At 2 seconds, the ball is at height: 80.4 meters
At 3 seconds, the ball is at height: 55.9 meters
At 4 seconds, the ball is at height: 21.6 meters
At 5 seconds, the ball is on the ground.
At 4.51754 seconds, the ball is on the ground.
*/