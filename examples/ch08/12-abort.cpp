#include <cstdlib>
#include <iostream>

void cleanup()
{
    std::cout << "Cleanup handler\n";
}

int main()
{
    if (std::atexit(cleanup) != 0)
    {
        return EXIT_FAILURE;
    }

    std::cout << "Unrecoverable state" << std::endl;
    std::abort();
}
