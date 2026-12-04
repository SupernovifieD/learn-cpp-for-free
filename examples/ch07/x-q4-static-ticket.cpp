#include <iostream>

int nextTicket()
{
    static int ticket{700};
    return ++ticket;
}

int main()
{
    std::cout << nextTicket() << ' ' << nextTicket() << ' ' << nextTicket()
              << '\n';
}
