#include <iostream>

int main()
{
    for (int left{0}, right{4}; left < right; ++left, --right)
    {
        std::cout << left << ' ' << right << '\n';
    }
}
