#include "cost.h"

#include <iostream>

void printReceiptTotal();

int main()
{
    std::cout << "Main total: " << addFee(10) << "\n";
    printReceiptTotal();
    return 0;
}
