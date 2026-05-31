/*
The best algorithm for determining whether a value exists in a sorted array is called binary search.
判断一个值是否存在于已排序数组中的最佳算法称为二分查找。

Binary search works as follows:
二分查找的工作原理如下：

Look at the center element of the array (if the array has an even number of elements, round down).
查看数组的中间元素（如果数组元素个数为偶数，则向下取整）。
If the center element is greater than the target element, discard the top half of the array (or recurse on the bottom half)
如果中间元素大于目标元素，则舍弃数组的上半部分（或在下半部分递归查找）。
If the center element is less than the target element, discard the bottom half of the array (or recurse on the top half).
如果中间元素小于目标元素，则舍弃数组的下半部分（或对上半部分进行递归）。
If the center element equals the target element, return the index of the center element.
如果中间元素等于目标元素，则返回中间元素的索引。
If you discard the entire array without finding the target element, return a sentinel that represents “not found” (in this case, we’ll use -1, since it’s an invalid array index).
如果舍弃整个数组后仍未找到目标元素，则返回一个表示“未找到”的标记值（本例中我们使用 -1，因为它是一个无效的数组索引）。
Because we can throw out half of the array with each iteration, this algorithm is very fast. Even with an array of a million elements, it only takes at most 20 iterations to determine whether a value exists in the array or not! However, it only works on sorted arrays.
由于每次迭代可以排除一半的数组元素，这种算法非常高效。即便面对包含百万级元素的数组，最多也只需 20 次迭代就能判断某个值是否存在！不过，该算法仅适用于已排序的数组。

Modifying an array (e.g. discarding half the elements in an array) is expensive, so typically we do not modify the array. Instead, we use two integers (min and max) to hold the indices of the minimum and maximum elements of the array that we’re interested in examining.
修改数组（例如丢弃数组中一半的元素）代价高昂，因此我们通常不会修改数组。相反，我们使用两个整数（min 和 max）来保存我们感兴趣检查的数组最小和最大元素的索引。

Let’s look at a sample of how this algorithm works, given an array { 3, 6, 7, 9, 12, 15, 18, 21, 24 }, and a target value of 7. At first, min = 0, max = 8, because we’re searching the whole array (the array is length 9, so the index of the last element is 8).
让我们看看这个算法如何工作的一个示例，给定数组 { 3, 6, 7, 9, 12, 15, 18, 21, 24 }，目标值为 7。最初，min = 0，max = 8，因为我们正在搜索整个数组（数组长度为 9，因此最后一个元素的索引为 8）。

Pass 1) We calculate the midpoint of min (0) and max (8), which is 4. Element #4 has value 12, which is larger than our target value. Because the array is sorted, we know that all elements with index equal to or greater than the midpoint (4) must be too large. So we leave min alone, and set max to 3.
第 1 轮）我们计算 min（0）和 max（8）的中点，即 4。索引为 4 的元素值为 12，大于我们的目标值。由于数组已排序，我们知道所有索引等于或大于中点（4）的元素都必然过大。因此我们保持 min 不变，并将 max 设为 3。
Pass 2) We calculate the midpoint of min (0) and max (3), which is 1. Element #1 has value 6, which is smaller than our target value. Because the array is sorted, we know that all elements with index equal to or lesser than the midpoint (1) must be too small. So we set min to 2, and leave max alone.
第 2 轮）我们计算 min（0）和 max（3）的中点，即 1。索引为 1 的元素值为 6，小于我们的目标值。由于数组已排序，我们知道所有索引等于或小于中点（1）的元素都必然过小。因此我们将 min 设为 2，并保持 max 不变。
Pass 3) We calculate the midpoint of min (2) and max (3), which is 2. Element #2 has value 7, which is our target value. So we return 2.
通过 3) 我们计算最小值（2）和最大值（3）的中点，即 2。元素 #2 的值为 7，正是我们的目标值。因此返回 2。
In C++20, calculating the midpoint can be done via calling std::midpoint. Prior to C++20, you’ll need to calculate the midpoint yourself -- in this case you can use min + ((max - min) / 2) to avoid overflow (when min and max are both positive).
在 C++20 中，可以通过调用 std::midpoint 来计算中点。在 C++20 之前，你需要自行计算中点——此时可以使用 min + ((max - min) / 2) 来避免溢出（当最小值和最大值均为正数时）。

*/
// 提示：当最小索引大于最大索引时，可以安全地认为目标元素不存在。

#include <cassert>
#include <iostream>
#include <numeric> // for std::midpoint

// array is the array to search over.
// target is the value we're trying to determine exists or not.
// min is the index of the lower bounds of the array we're searching.
// max is the index of the upper bounds of the array we're searching.
// binarySearch() should return the index of the target element if the target is found, -1 otherwise
int binarySearch(const int *array, int target, int min, int max)
{
    // 判断数组是否存在
    assert(array); // make sure array exists
    // 当min <= max，则继续查找
    while (min <= max)
    {
        // implement this iteratively
        // 计算min 与 max 的中点 (min + (max -min) / 2)
        int midpoint{std::midpoint(min, max)};
        // Before C++20
        // int midpoint{ min + ((max-min) / 2) }; // this way of calculating midpoint avoids overflow

        // 判断中点值与目标值的大小；以便更新索引
        if (array[midpoint] > target)
        {
            // if array[midpoint] > target, then we know the number must be in the lower half of the array
            // we can use midpoint - 1 as the upper index, since we don't need to retest the midpoint next iteration
            // 在素组的左侧；所以索引范围缩小到 [min, midpoint - 1]
            max = midpoint - 1;
        }
        else if (array[midpoint] < target)
        {
            // if array[midpoint] < target, then we know the number must be in the upper half of the array
            // we can use midpoint + 1 as the lower index, since we don't need to retest the midpoint next iteration
            // 在素组的右侧；所以索引范围缩小到 [midpoint + 1, max]
            min = midpoint + 1;
        }
        else
        {
            // 寻找值就是中点值
            return midpoint;
        }
    }
    // 找不到目标值;返回-1哨兵值；
    return -1;
}
// b) Write a recursive version of the binarySearch function.b) 编写二分查找函数的递归版本。
#include <cassert>
#include <numeric> // for std::midpoint

// array is the array to search over.
// target is the value we're trying to determine exists or not.
// min is the index of the lower bounds of the array we're searching.
// max is the index of the upper bounds of the array we're searching.
// binarySearch() should return the index of the target element if the target is found, -1 otherwise
int binarySearch(const int *array, int target, int min, int max)
{
    assert(array); // make sure array exists

    // implement this recursively

    if (min > max)
        return -1;

    int midpoint{std::midpoint(min, max)};
    // Before C++20
    // int midpoint{ min + ((max-min) / 2) }; // this way of calculating midpoint avoids overflow

    if (array[midpoint] > target)
    {
        //// 在素组的左侧；所以索引范围缩小到 [min, midpoint - 1]
        return binarySearch(array, target, min, midpoint - 1);
    }
    else if (array[midpoint] < target)
    {
        // 在素组的右侧；所以索引范围缩小到 [midpoint + 1, max]
        return binarySearch(array, target, midpoint + 1, max);
    }

    return midpoint;
}

/*
Tip  提示

std::binary_search returns true if a value exists in a sorted list.
std::binary_search 如果值存在于已排序列表中，则返回 true。
std::equal_range returns the iterators to the first and last element with a given value.
std::equal_range 返回指向具有给定值的第一个和最后一个元素的迭代器。

Don’t use these functions to solve the quiz, but use them in the future if you need a binary search.
不要使用这些函数来解决小测验，但将来如果需要二分查找，请使用它们。

*/