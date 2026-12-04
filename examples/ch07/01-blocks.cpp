#include <iostream>

void printPrice(int age)
{
    int price{12};

    if (age < 16)
    {
        int discount{4};
        price -= discount;
    }

    std::cout << "Price: " << price << "\n";
}

int main()
{
    printPrice(14);
    printPrice(30);
    return 0;
}
