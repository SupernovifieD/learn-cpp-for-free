// expect-fail: a fallthrough between case bodies must be marked
// passes-without: -Werror
#include <iostream>

int main()
{
    int level{1};

    switch (level)
    {
        case 1:
            std::cout << "Visitor tools\n";
        case 2:
            std::cout << "Shared tools\n";
            break;
        default:
            break;
    }
}
