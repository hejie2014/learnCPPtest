#include <iostream>
#include <fstream>

int main()
{
    // We'll pass the ios:app flag to tell the ofstream to append
    // rather than rewrite the file. We do not need to pass in std::ios::out
    // because ofstream defaults to std::ios::out
    std::ofstream outf{"Sample.txt", std::ios::app};

    // If we couldn't open the output file stream for writing
    if (!outf)
    {
        // Print an error and exit
        std::cerr << "Uh oh, Sample.txt could not be opened for writing!\n";
        return 1;
    }

    outf << "This is line 3\n";
    outf << "This is line 4\n";

    return 0;

    // When outf goes out of scope, the ofstream
    // destructor will close the file
}
/*
Now if we take a look at Sample.txt (using one of the above sample programs that prints its contents, or loading it in a text editor), we will see the following:
现在，如果我们查看 Sample.txt（使用上述某个能打印其内容的示例程序，或在文本编辑器中打开它），将会看到以下内容：

This is line 1
This is line 2
This is line 3
This is line 4
*/

/*
Explicitly opening files using open()
使用 open() 显式打开文件

Just like it is possible to explicitly close a file stream using close(), it’s also possible to explicitly open a file stream using open(). open() works just like the file stream constructors -- it takes a file name and an optional file mode.
就像可以使用 close() 显式关闭文件流一样，也可以使用 open() 显式打开文件流。open() 的工作方式与文件流构造函数相同——它接受一个文件名和一个可选的打开模式。

For example:  例如：

std::ofstream outf{ "Sample.txt" };
outf << "This is line 1\n";
outf << "This is line 2\n";
outf.close(); // explicitly close the file

// Oops, we forgot something
outf.open("Sample.txt", std::ios::app);
outf << "This is line 3\n";
outf.close();
  已复制！
You can find more information about the open() function here.
你可以在这里找到关于 open() 函数的更多信息。
*/
std::ofstream outf{"Sample.txt"};
outf << "This is line 1\n";
outf << "This is line 2\n";
outf.close(); // explicitly close the file

// Oops, we forgot something
outf.open("Sample.txt", std::ios::app);
outf << "This is line 3\n";
outf.close();