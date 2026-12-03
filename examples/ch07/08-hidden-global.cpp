#include <iostream>

int g_availableSeats{3};

void printAvailability()
{
    --g_availableSeats;
    std::cout << "Shown inside function: " << g_availableSeats << "\n";
}

int main()
{
    std::cout << "Before call: " << g_availableSeats << "\n";
    printAvailability();
    std::cout << "After call: " << g_availableSeats << "\n";
    return 0;
}
