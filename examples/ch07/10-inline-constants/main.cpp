#include "constants.h"

#include <iostream>

void printInvoiceTotal(int subtotal);

int main()
{
    constexpr int subtotal{26};
    std::cout << "Free delivery starts at: " << pricing::g_freeDeliveryThreshold
              << '\n';
    printInvoiceTotal(subtotal);
    return 0;
}
