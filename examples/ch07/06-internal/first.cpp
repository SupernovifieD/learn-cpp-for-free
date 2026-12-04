#include <iostream>

static int g_fileCode{11};

static void printCode()
{
    std::cout << "First file code: " << g_fileCode << "\n";
}

void printFirstCode()
{
    printCode();
}
