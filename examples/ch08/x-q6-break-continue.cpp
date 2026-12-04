#include <iostream>

int main()
{
    for (int ticket{1}; ticket <= 10; ++ticket)
    {
        if (ticket == 8)
        {
            break;
        }

        if (ticket % 3 == 0)
        {
            continue;
        }

        std::cout << ticket << '\n';
    }
}
