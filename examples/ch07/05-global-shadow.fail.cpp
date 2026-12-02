// expect-fail: a local variable hides the global with the same name
// passes-without: -Werror
#include <iostream>

int g_score{40};

int main()
{
    int g_score{2};
    std::cout << "Local: " << g_score << "\n";
    std::cout << "Global: " << ::g_score << "\n";
    return 0;
}
