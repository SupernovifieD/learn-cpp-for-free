#include <iostream>

int accessLevel(bool registered, bool suspended)
{
    if (!registered)
    {
        return 0;
    }

    if (suspended)
    {
        return 1;
    }

    return 2;
}

int main()
{
    std::cout << "Guest: " << accessLevel(false, false) << '\n';
    std::cout << "Paused: " << accessLevel(true, true) << '\n';
    std::cout << "Active: " << accessLevel(true, false) << '\n';
}
