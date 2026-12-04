#include <iostream>

void printAccess(int level)
{
    switch (level)
    {
        case 1:
        {
            std::cout << "Loading visitor tools\n";
        }
            [[fallthrough]];
        case 2:
        case 3:
        {
            std::cout << "Loading shared tools\n";
            break;
        }
        default:
        {
            std::cout << "No tools\n";
            break;
        }
    }
}

int main()
{
    printAccess(1);
    printAccess(3);
}
