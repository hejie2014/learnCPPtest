/*
为你在上一道小测验中编写的冒泡排序算法添加两项优化：

Notice how with each iteration of bubble sort, the biggest number remaining gets bubbled to the end of the array. After the first iteration, the last array element is sorted. After the second iteration, the second to last array element is sorted too. And so on… With each iteration, we don’t need to recheck elements that we know are already sorted. Change your loop to not re-check elements that are already sorted.
注意，在冒泡排序的每次迭代中，剩余的最大数字会像气泡一样浮到数组末尾。第一次迭代后，最后一个数组元素已排序；第二次迭代后，倒数第二个元素也已排序，以此类推……每次迭代时，我们无需重新检查已知已排序的元素。请修改你的循环，使其不再重新检查已排序的元素。
If we go through an entire iteration without doing a swap, then we know the array must already be sorted. Implement a check to determine whether any swaps were made this iteration, and if not, terminate the loop early. If the loop was terminated early, print on which iteration the sort ended early.
如果在整个迭代过程中没有进行任何交换，则说明数组已经有序。请实现一个检查机制，判断本次迭代是否发生了交换，如果没有，则提前终止循环。若循环提前终止，需输出排序是在第几次迭代时结束的。
*/
#include <iostream>
#include <iterator> // for std::size
#include <utility>

int main()
{
    int array[]{6, 3, 2, 9, 7, 1, 5, 4, 8};
    constexpr int length{static_cast<int>(std::size(array))}; // C++17
                                                              //  constexpr int length{ sizeof(array) / sizeof(array[0]) }; // use instead if not C++17 capable

    // Step through each element of the array except the last
    for (int iteration{0}; iteration < length - 1; ++iteration)
    {
        // Account for the fact that the last element is already sorted with each subsequent iteration
        // so our array "ends" one element sooner
        int endOfArrayIndex{length - iteration};
        // 提前判断：如果已经排好序了，则不需要再排序了
        bool swapped{false}; // Keep track of whether any elements were swapped this iteration

        // Search through all elements up to the end of the array - 1
        // The last element has no pair to compare against
        for (int currentIndex{0}; currentIndex < endOfArrayIndex - 1; ++currentIndex)
        {
            // If the current element is larger than the element after it
            if (array[currentIndex] > array[currentIndex + 1])
            {
                // Swap them
                std::swap(array[currentIndex], array[currentIndex + 1]);
                // 交换了数据；swapped置为true
                swapped = true;
            }
        }

        // If we haven't swapped any elements this iteration, we're done early
        // 如果没有交换；已经排序；则提前结束
        if (!swapped)
        {
            // iteration is 0 based, but counting iterations is 1-based.  So add 1 here to adjust.
            std::cout << "Early termination on iteration: " << iteration + 1 << '\n';
            break;
        }
    }

    // Now print our sorted array as proof it works
    for (int index{0}; index < length; ++index)
        std::cout << array[index] << ' ';

    std::cout << '\n';

    return 0;
}