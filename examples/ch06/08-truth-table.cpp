#include <iostream>

void printRow(bool left, bool right)
{
    std::cout << left << ',' << right << ' ' << (left && right) << ' '
              << (left || right) << "\n";
}

int main()
{
    std::cout << std::boolalpha;
    printRow(false, false);
    printRow(false, true);
    printRow(true, false);
    printRow(true, true);
    return 0;
}
