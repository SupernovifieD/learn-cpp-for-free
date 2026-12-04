#include "pricing.h"

#include <iostream>

void printHeading()
{
    std::cout << "Regional price\n";
}

int main()
{
    namespace costs = pricing;

    ::printHeading();
    int price{costs::basePrice()};
    std::cout << costs::regional::addTax(price) << "\n";
    return 0;
}
