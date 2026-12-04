// expect-fail: an inner local hides the outer local with the same name
// passes-without: -Werror
#include <iostream>

int main()
{
    int score{10};
    std::cout << "Outer: " << score << "\n";

    {
        int score{20};
        std::cout << "Inner: " << score << "\n";
    }

    return 0;
}
