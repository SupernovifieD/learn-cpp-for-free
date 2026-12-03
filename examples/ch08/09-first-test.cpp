#include <iostream>

int main()
{
    int limit{};
    int whilePasses{};

    while (whilePasses < limit)
    {
        ++whilePasses;
    }

    int doWhilePasses{};

    do
    {
        ++doWhilePasses;
    } while (doWhilePasses < limit);

    std::cout << "while " << whilePasses << '\n';
    std::cout << "do-while " << doWhilePasses << '\n';
}
