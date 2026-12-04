#include <iostream>

static int g_fileCode{22};

static void printCode()
{
    std::cout << "Second file code: " << g_fileCode << "\n";
}

void printSecondCode()
{
    printCode();
}
