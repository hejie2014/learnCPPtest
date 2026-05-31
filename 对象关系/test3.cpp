#include <iostream>
#include <string>
#include <string_view>

class Car
{
private:
    std::string m_name{};
    int m_id{};

public:
    Car(std::string_view name, int id)
        : m_name{name}, m_id{id}
    {
    }

    const std::string &getName() const { return m_name; }
    int getId() const { return m_id; }
};

// Our CarLot is essentially just a static array of Cars and a lookup function to retrieve them.
// Because it's static, we don't need to allocate an object of type CarLot to use it
namespace CarLot
{
    Car carLot[4]{{"Prius", 4}, {"Corolla", 17}, {"Accord", 84}, {"Matrix", 62}};

    Car *getCar(int id)
    {
        for (auto &car : carLot)
        {
            if (car.getId() == id)
            {
                return &car;
            }
        }

        return nullptr;
    }
};

class Driver
{
private:
    std::string m_name{};
    int m_carId{}; // we're associated with the Car by ID rather than pointer

public:
    Driver(std::string_view name, int carId)
        : m_name{name}, m_carId{carId}
    {
    }

    const std::string &getName() const { return m_name; }
    int getCarId() const { return m_carId; }
};

int main()
{
    Driver d{"Franz", 17}; // Franz is driving the car with ID 17

    Car *car{CarLot::getCar(d.getCarId())}; // Get that car from the car lot

    if (car)
        std::cout << d.getName() << " is driving a " << car->getName() << '\n';
    else
        std::cout << d.getName() << " couldn't find his car\n";

    return 0;
}

/*
我们一直使用指针或引用来直接连接对象。然而在关联关系中，这并非严格必要。任何能够将两个对象关联起来的数据类型都足以胜任。在以下示例中，我们展示了 Driver 类如何在不包含 Car 指针或引用成员的情况下，与 Car 建立单向关联关系：

In the above example, we have a CarLot holding our cars. The Driver, who needs a car, doesn’t have a pointer to his Car -- instead, he has the ID of the car, which we can use to get the Car from the CarLot when we need it.
在上面的例子中，我们有一个 CarLot 来存放我们的汽车。需要汽车的 Driver 并没有指向他汽车的指针——相反，他拥有汽车的 ID，当我们需要时，可以通过这个 ID 从 CarLot 中获取汽车。

In this particular example, doing things this way is kind of silly, since getting the Car out of the CarLot requires an inefficient lookup (a pointer connecting the two is much faster). However, there are advantages to referencing things by a unique ID instead of a pointer. For example, you can reference things that are not currently in memory (maybe they’re in a file, or in a database, and can be loaded on demand). Also, pointers can take 4 or 8 bytes -- if space is at a premium and the number of unique objects is fairly low, referencing them by an 8-bit or 16-bit integer can save lots of memory.
在这个特定示例中，采用这种方式显得有些笨拙，因为从 CarLot 中获取 Car 需要进行低效的查找（使用指针连接两者会快得多）。不过，通过唯一 ID 而非指针来引用对象也有其优势。例如，你可以引用当前不在内存中的对象（可能存储在文件或数据库中，可按需加载）。此外，指针可能占用 4 或 8 字节——如果空间有限且唯一对象数量较少，使用 8 位或 16 位整数来引用它们可以节省大量内存。
*/