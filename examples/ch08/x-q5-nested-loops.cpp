#include <iostream>

int main()
{
    for (int row{1}; row <= 3; ++row)
    {
        for (int mark{}; mark < row; ++mark)
        {
            std::cout << '#';
        }

        std::cout << '\n';
    }
}
