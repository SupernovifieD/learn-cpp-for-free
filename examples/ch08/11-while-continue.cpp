#include <iostream>

int main()
{
    int count{};

    while (count < 5)
    {
        ++count;

        if (count % 2 == 0)
        {
            continue;
        }

        std::cout << count << '\n';
    }
}
