#include <iostream>

int main()
{
    int total{};

    std::cout << "Number (0 stops): ";
    int value{};
    std::cin >> value;

    while (value != 0)
    {
        total += value;
        std::cout << "Total: " << total << '\n';

        std::cout << "Number (0 stops): ";
        std::cin >> value;
    }

    std::cout << "Final total: " << total << '\n';
}
