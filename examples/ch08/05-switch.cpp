#include <iostream>

void printDock(int dock)
{
    switch (dock)
    {
        case 1:
            std::cout << "North dock\n";
            break;
        case 2:
            std::cout << "South dock\n";
            break;
        default:
            std::cout << "Unknown dock\n";
            break;
    }
}

int main()
{
    printDock(2);
    printDock(9);
}
