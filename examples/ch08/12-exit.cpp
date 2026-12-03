#include <cstdlib>
#include <iostream>

void closeReport()
{
    std::cout << "Close report\n";
}

void closeLog()
{
    std::cout << "Close log\n";
}

int main()
{
    if (std::atexit(closeReport) != 0 || std::atexit(closeLog) != 0)
    {
        return EXIT_FAILURE;
    }

    std::cout << "Before exit\n";
    std::exit(3);
}
