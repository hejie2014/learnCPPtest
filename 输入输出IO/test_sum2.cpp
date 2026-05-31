/*
fstream 类能够同时读写文件——几乎可以！这里有一个重要的注意事项：无法在读取和写入之间随意切换。一旦执行了读取或写入操作，切换两者的唯一方法是执行修改文件位置的操作（例如 seek）。如果你实际上不想移动文件指针（因为它已经在目标位置），你始终可以 seek 到当前位置。

// assume iofile is an object of type fstream
iofile.seekg(iofile.tellg(), std::ios::beg); // seek to current file position
If you do not do this, any number of strange and bizarre things may occur.
如果不这样做，可能会发生各种奇怪和诡异的事情。

(Note: Although it may seem that iofile.seekg(0, std::ios::cur) would also work, it appears some compilers may optimize this away).
（注意：虽然看起来 iofile.seekg(0, std::ios::cur) 也能生效，但某些编译器可能会将其优化掉）。

One other bit of trickiness: Unlike ifstream, where we could say while (inf) to determine if there was more to read, this will not work with fstream.
另一个棘手之处在于：与 ifstream 不同，我们可以通过 while (inf) 来判断是否还有内容可读，但这种方法对 fstream 并不适用。

Let’s do a file I/O example using fstream. We’re going to write a program that opens a file, reads its contents, and changes any vowels it finds to a ‘#’ symbol.
让我们用一个 fstream 的文件 I/O 示例来演示。我们将编写一个程序，打开文件、读取其内容，并将其中找到的所有元音字母替换为 '#' 符号。
*/

#include <fstream>
#include <iostream>
#include <string>

int main()
{
    // Note we have to specify both in and out because we're using fstream
    std::fstream iofile{"Sample.txt", std::ios::in | std::ios::out};

    // If we couldn't open iofile, print an error
    if (!iofile)
    {
        // Print an error and exit
        std::cerr << "Uh oh, Sample.txt could not be opened!\n";
        return 1;
    }

    char chChar{}; // we're going to do this character by character

    // While there's still data to process
    while (iofile.get(chChar))
    {
        switch (chChar)
        {
        // If we find a vowel
        case 'a':
        case 'e':
        case 'i':
        case 'o':
        case 'u':
        case 'A':
        case 'E':
        case 'I':
        case 'O':
        case 'U':

            // Back up one character
            iofile.seekg(-1, std::ios::cur);

            // Because we did a seek, we can now safely do a write, so
            // let's write a # over the vowel
            iofile << '#';

            // Now we want to go back to read mode so the next call
            // to get() will perform correctly.  We'll seekg() to the current
            // location because we don't want to move the file pointer.
            iofile.seekg(iofile.tellg(), std::ios::beg);

            break;
        }
    }

    return 0;
}