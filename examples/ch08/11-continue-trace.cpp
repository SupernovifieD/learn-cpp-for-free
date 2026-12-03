#include <iostream>

int main()
{
    for (int pass{1}; pass <= 6; ++pass)
    {
        if (pass % 2 == 0)
        {
            std::cout << pass << " skipped\n";
            continue;
        }

        std::cout << pass << " used\n";
    }
}
