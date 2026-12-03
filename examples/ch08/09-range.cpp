#include <iostream>

int main()
{
    int number{};

    do
    {
        std::cout << "Number from 1 to 5: ";
        std::cin >> number;
    } while (number < 1 || number > 5);

    std::cout << "Accepted: " << number << '\n';
}
