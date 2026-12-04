#include <iostream>

void printLaneAction(char signal)
{
    switch (signal)
    {
        case 'G':
            std::cout << "Open lane\n";
            break;
        case 'H':
            std::cout << "Hold vehicle\n";
            break;
        default:
            std::cout << "Request inspection\n";
            break;
    }
}

int main()
{
    printLaneAction('G');
    printLaneAction('H');
    printLaneAction('X');
}
