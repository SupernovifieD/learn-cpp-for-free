#include <iostream>

int wrapPosition(int movement)
{
    int position{movement % 12};
    return position < 0 ? position + 12 : position;
}

int main()
{
    std::cout << "14 steps: " << wrapPosition(14) << "\n";
    std::cout << "-2 steps: " << wrapPosition(-2) << "\n";
    return 0;
}
