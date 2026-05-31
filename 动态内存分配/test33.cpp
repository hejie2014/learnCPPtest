#include <bits/stdc++.h>
using namespace std;

class IntArray
{
public:
    // default constructor
    IntArray() : arr(nullptr), s(0)
    {
        cout << "Default constructor called" << endl;
    }

    // constructor with the size
    IntArray(size_t sz) : s(sz)
    {
        cout << "size constructor called" << endl;
        arr = new int[sz]{};
    }

    // copy constructor
    IntArray(const IntArray &other) : s(other.s)
    {
        cout << "copy constructor called" << endl;
        arr = new int[s];
        for (size_t i = 0; i < s; ++i)
        {
            arr[i] = other.arr[i];
        }
    }

    // initializer list constructor
    IntArray(const initializer_list<int> &l) : s(l.size())
    {
        cout << "list constructor called" << endl;
        size_t i = 0;
        for (const auto e : l)
        {
            arr[i] = e;
            ++i;
        }
    }
    // assignment operator
    const IntArray &operator=(const IntArray &other)
    {
        cout << "assignment operator called" << endl;
        if (s != other.s)
        {
            delete[] arr;
            s = other.s;
            arr = new int[s];
        }

        for (size_t i = 0; i < s; ++i)
        {
            arr[i] = other.arr[i];
        }
        return other;
    }

    // subscript operator
    int &operator[](size_t i)
    {
        return arr[i];
    }

    void print()
    {
        int *b = arr;
        int *e = arr + s;
        cout << "Array : ";
        for (; b != e; ++b)
        {
            cout << *b << " ";
        }
        cout << endl;
    }

    // destructor
    ~IntArray()
    {
        cout << "destructor called" << endl;
        delete[] arr;
    }

private:
    int *arr;
    size_t s;
};

int main()
{

    // Array of 4 IntArray
    IntArray a[4]{};
    cout << endl;
    // default constructor will be called
    // now i have an array of 4 IntArray each is default constructed

    // constructor with size then assignment operator
    a[0] = IntArray(4);
    for (size_t i = 0; i < 4; ++i)
    {
        a[0][i] = static_cast<int>(i + 1);
    }
    cout << endl;

    // assinment operator
    a[1] = a[0];
    cout << endl;

    // initializer_list constructor then assignment operator
    a[2] = {2, 3, 4, 5};
    cout << endl;

    // initializer_list constructor then assignment operator
    IntArray c{2, 3, 4, 5};
    a[3] = c;
    cout << endl;

    for (size_t i = 0; i < 4; ++i)
    {
        a[i].print();
    }
    cout << "\n\n\n";

    // i wanna have a dynamically allocated array of IntArray
    IntArray *p = new IntArray[4];
    cout << endl;
    // default constructor will be called
    // now i have an array of 4 IntArray each is default constructed

    // constructor with size then assignment operator
    p[0] = IntArray(4);
    for (size_t i = 0; i < 4; ++i)
    {
        p[0][i] = static_cast<int>(i + 1);
    }
    cout << endl;

    // assinment operator
    p[1] = p[0];
    cout << endl;

    // initializer_list constructor then assignment operator
    p[2] = {2, 3, 4, 5};
    cout << endl;

    // assignment operator
    p[3] = c;
    cout << endl;

    for (size_t i = 0; i < 4; ++i)
    {
        p[i].print();
    }
    // manually deallocating the dynamically allocated array
    delete[] p;
    // automatically will destruct the first array (RAII)
}