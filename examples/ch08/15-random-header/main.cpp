#include "Random.h"

#include <iostream>

void printBadgeRoll();

int main()
{
    std::cout << "Main roll: " << chance::between(1, 6) << '\n';
    printBadgeRoll();
}
