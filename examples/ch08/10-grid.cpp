#include <iostream>

int main()
{
    for (int row{1}; row <= 2; ++row)
    {
        for (int column{1}; column <= 3; ++column)
        {
            std::cout << row << ' ' << column << '\n';
        }
    }
}
