#include <iostream>

int main()
{
    int row{1};

    while (row <= 2)
    {
        int column{1};

        while (column <= 3)
        {
            std::cout << row << ' ' << column << '\n';
            ++column;
        }

        ++row;
    }
}
