#include <iostream>

namespace pricing
{
int addFee(int subtotal)
{
    return subtotal + 4;
}

int addTax(int subtotal)
{
    return subtotal + 2;
}
} // namespace pricing

int main()
{
    std::cout << "Qualified: " << pricing::addTax(20) << '\n';

    using pricing::addFee;
    std::cout << "Imported one name: " << addFee(20) << '\n';
    return 0;
}
