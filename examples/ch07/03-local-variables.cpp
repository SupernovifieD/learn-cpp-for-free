#include <iostream>

void printAdjustedTotal(int startingTotal)
{
    int adjustment{2};
    int localTotal{startingTotal + adjustment};
    std::cout << "Local total: " << localTotal << "\n";
}

int main()
{
    printAdjustedTotal(5);
    printAdjustedTotal(5);
    return 0;
}
