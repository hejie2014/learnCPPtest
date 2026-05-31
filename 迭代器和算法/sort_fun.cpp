#include <functional> // std::function
#include <iostream>
#include <iterator>
#include <utility>

// sort accepts a comparison function
void sort(int *begin, int *end, std::function<bool(int, int)> compare)
{
    for (auto startElement{begin}; startElement != end - 1; ++startElement)
    {
        auto smallestElement{startElement};

        for (auto currentElement{std::next(startElement)}; currentElement != end; ++currentElement)
        {
            // the comparison function is used to check if the current element should be ordered
            // before the currently "smallest" element.
            // 注意参数的顺序是当前位置与前一个位置；
            // 如果当前位置比前一个位置大，则交换位置
            // 10 30 ==> 30 > 10 交换 ==》 降序
            if (compare(*currentElement, *smallestElement))
            {
                smallestElement = currentElement;
            }
        }

        std::swap(*startElement, *smallestElement);
    }
}

int main()
{
    int array[]{2, 1, 9, 4, 5};

    // use std::greater to sort in descending order
    // (We have to use the global namespace selector to prevent a collision
    // between our sort function and std::sort.)
    ::sort(std::begin(array), std::end(array), std::greater{});

    for (auto i : array)
    {
        std::cout << i << ' ';
    }

    std::cout << '\n';

    return 0;
}