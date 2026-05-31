#include <iostream>
#include <iterator>
#include <utility>

int main()
{
    int array[]{30, 50, 20, 10, 40};
    constexpr int length{static_cast<int>(std::size(array))};

    // Step through each element of the array
    // (except the last one, which will already be sorted by the time we get there)
    for (int startIndex{0}; startIndex < length - 1; ++startIndex)
    {
        // smallestIndex is the index of the smallest element we’ve encountered this iteration
        // Start by assuming the smallest element is the first element of this iteration
        // 假设最小索引就是当前迭代的第一个元素
        int smallestIndex{startIndex};

        // Then look for a smaller element in the rest of the array
        // 与剩下的数据做比较；
        for (int currentIndex{startIndex + 1}; currentIndex < length; ++currentIndex)
        {
            // If we've found an element that is smaller than our previously found smallest
            // 找到最小；交换索引
            if (array[currentIndex] < array[smallestIndex])
                // then keep track of it
                smallestIndex = currentIndex;
        }

        // smallestIndex is now the index of the smallest element in the remaining array
        // swap our start element with our smallest element (this sorts it into the correct place)
        std::swap(array[startIndex], array[smallestIndex]);
    }

    // Now that the whole array is sorted, print our sorted array as proof it works
    for (int index{0}; index < length; ++index)
        std::cout << array[index] << ' ';

    std::cout << '\n';

    return 0;
}
//
#include <algorithm> // for std::sort
#include <iostream>
#include <iterator> // for std::size

int main()
{
    int array[]{30, 50, 20, 10, 40};

    std::sort(std::begin(array), std::end(array));

    for (int i{0}; i < static_cast<int>(std::size(array)); ++i)
        std::cout << array[i] << ' ';

    std::cout << '\n';

    return 0;
}