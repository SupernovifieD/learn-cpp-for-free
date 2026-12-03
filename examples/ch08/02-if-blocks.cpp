#include <iostream>

void greetAtGate(bool badgeValid)
{
    if (badgeValid)
    {
        std::cout << "Gate opened\n";
        std::cout << "Welcome inside\n";
    }
    else
    {
        std::cout << "Ask the desk for help\n";
    }
}

int main()
{
    greetAtGate(true);
    greetAtGate(false);
}
