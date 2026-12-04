#include <iostream>

int integerPower(int base, int exponent)
{
    int result{1};

    for (int count{}; count < exponent; ++count)
    {
        result *= base;
    }

    return result;
}

int main()
{
    for (int exponent{}; exponent <= 8; ++exponent)
    {
        std::cout << exponent << ' ' << integerPower(2, exponent) << '\n';
    }
}
