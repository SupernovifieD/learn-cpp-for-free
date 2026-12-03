#include <iostream>

int crateCost(int crateCount);
int labelCost(int labelCount);

int main()
{
    std::cout << "Total: " << crateCost(3) + labelCost(4) << '\n';
}
