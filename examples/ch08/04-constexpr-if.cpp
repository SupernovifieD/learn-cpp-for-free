#include <iostream>

int main()
{
    constexpr bool compactLabels{true};

    if constexpr (compactLabels)
    {
        std::cout << "Label: 42\n";
    }
    else
    {
        std::cout << "Package label number: 42\n";
    }
}
