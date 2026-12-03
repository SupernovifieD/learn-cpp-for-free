#include <iostream>

int main()
{
    std::cout << "Command (p/s): ";
    char command{};
    std::cin >> command;

    switch (command)
    {
        case 'p':
            std::cout << "Print label\n";
            break;
        case 's':
            std::cout << "Save label\n";
            break;
        default:
            std::cout << "Unknown command\n";
            break;
    }
}
