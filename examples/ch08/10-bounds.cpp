#include <iostream>

int main()
{
    int exclusivePasses{};

    for (int count{}; count < 5; ++count)
    {
        ++exclusivePasses;
    }

    int inclusivePasses{};

    for (int count{}; count <= 5; ++count)
    {
        ++inclusivePasses;
    }

    std::cout << "exclusive " << exclusivePasses << '\n';
    std::cout << "inclusive " << inclusivePasses << '\n';
}
