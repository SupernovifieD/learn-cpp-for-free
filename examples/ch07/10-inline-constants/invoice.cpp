#include "constants.h"

#include <iostream>

void printInvoiceTotal(int subtotal)
{
    std::cout << "Subtotal with delivery: " << subtotal + pricing::g_deliveryFee
              << '\n';
}
