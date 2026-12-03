#include <iostream>

static int g_fileCode{7};
int g_sharedCode{9};

void printCounts()
{
    int automaticCount{1};
    static int persistentCount{0};
    ++persistentCount;

    std::cout << "automatic=" << automaticCount
              << " persistent=" << persistentCount << '\n';
}

int main()
{
    printCounts();
    printCounts();
    std::cout << "private=" << g_fileCode << " shared=" << g_sharedCode << '\n';
    return 0;
}
