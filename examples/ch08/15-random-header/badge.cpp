#include "Random.h"

#include <iostream>

void printBadgeRoll()
{
    std::cout << "Badge roll: " << chance::between(1, 6) << '\n';
}
