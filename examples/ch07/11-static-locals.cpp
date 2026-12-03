#include <iostream>

void printCounters(int call)
{
    int automaticCount{1};
    static int persistentCount{0};
    ++persistentCount;

    std::cout << call << ' ' << automaticCount << ' ' << persistentCount
              << '\n';
}

int main()
{
    printCounters(1);
    printCounters(2);
    printCounters(3);
    return 0;
}
