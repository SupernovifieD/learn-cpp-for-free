// expect-fail: output binds to the condition before the conditional operator
// passes-without: -Werror
#include <iostream>

int main()
{
    bool isMember{true};
    std::cout << isMember ? 6 : 8;
    return 0;
}
