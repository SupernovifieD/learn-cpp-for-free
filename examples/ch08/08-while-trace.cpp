#include <iostream>

int main()
{
    int count{1};
    int total{};

    while (count <= 4)
    {
        total += count;
        std::cout << count << ' ' << count << ' ' << total << '\n';
        ++count;
    }
}
