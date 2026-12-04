#include <iostream>
#include <random>

int main()
{
    std::mt19937 engine{};
    engine.discard(9'999);
    std::cout << engine() << '\n';
}
