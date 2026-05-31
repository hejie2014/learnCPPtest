#include <utility> // for std::swap
#include <iostream>

// Note our user-defined comparison is the third parameter
void selectionSort(int *array, int size, bool (*comparisonFcn)(int, int))
{
    if (!array || !comparisonFcn)
        return;

    // Step through each element of the array
    for (int startIndex{0}; startIndex < (size - 1); ++startIndex)
    {
        // bestIndex is the index of the smallest/largest element we've encountered so far.
        int bestIndex{startIndex};

        // Look for smallest/largest element remaining in the array (starting at startIndex+1)
        for (int currentIndex{startIndex + 1}; currentIndex < size; ++currentIndex)
        {
            // If the current element is smaller/larger than our previously found smallest
            if (comparisonFcn(array[bestIndex], array[currentIndex])) // COMPARISON DONE HERE
            {
                // This is the new smallest/largest number for this iteration
                bestIndex = currentIndex;
            }
        }

        // Swap our start element with our smallest/largest element
        std::swap(array[startIndex], array[bestIndex]);
    }
}

// Here is a comparison function that sorts in ascending order
// (Note: it's exactly the same as the previous ascending() function)
bool ascending(int x, int y)
{
    return x > y; // swap if the first element is greater than the second
}

// Here is a comparison function that sorts in descending order
bool descending(int x, int y)
{
    return x < y; // swap if the second element is greater than the first
}

// This function prints out the values in the array
void printArray(int *array, int size)
{
    if (!array)
        return;

    for (int index{0}; index < size; ++index)
    {
        std::cout << array[index] << ' ';
    }

    std::cout << '\n';
}

int main()
{
    int array[9]{3, 7, 9, 5, 6, 1, 8, 2, 4};

    // Sort the array in descending order using the descending() function
    selectionSort(array, 9, descending);
    printArray(array, 9);

    // Sort the array in ascending order using the ascending() function
    selectionSort(array, 9, ascending);
    printArray(array, 9);

    return 0;
}
/*
9 8 7 6 5 4 3 2 1
1 2 3 4 5 6 7 8 9
*/

bool evensFirst(int x, int y)
{
    // if x is even and y is odd, x goes first (no swap needed)
    if ((x % 2 == 0) && !(y % 2 == 0))
        return false;

    // if x is odd and y is even, y goes first (swap needed)
    if (!(x % 2 == 0) && (y % 2 == 0))
        return true;

    // otherwise sort in ascending order
    return ascending(x, y);
}

int main()
{
    int array[9]{3, 7, 9, 5, 6, 1, 8, 2, 4};

    selectionSort(array, 9, evensFirst);
    printArray(array, 9);

    return 0;
}
/*
2 4 6 8 1 3 5 7 9
*/

// Default the sort to ascending sort
void selectionSort(int *array, int size, bool (*comparisonFcn)(int, int) = ascending);

/*
使用类型别名美化函数指针

Let’s face it -- the syntax for pointers to functions is ugly. However, type aliases can be used to make pointers to functions look more like regular variables:
说实话——指向函数的指针语法确实很难看。不过，类型别名可以让函数指针看起来更像普通变量：

using ValidateFunction = bool(*)(int, int);
This defines a type alias called “ValidateFunction” that is a pointer to a function that takes two ints and returns a bool.
这定义了一个名为“ValidateFunction”的类型别名，它是一个指向函数的指针，该函数接受两个整数并返回一个布尔值。

Now instead of doing this:
现在不用这样做：

bool validate(int x, int y, bool (*fcnPtr)(int, int)); // ugly
You can do this:  你可以这样做：

bool validate(int x, int y, ValidateFunction pfcn) // clean


*/