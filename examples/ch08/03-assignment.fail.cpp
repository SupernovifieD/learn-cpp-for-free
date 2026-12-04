// expect-fail: the condition assigns 4 instead of comparing with 4
// passes-without: -Werror
#include <iostream>

int main()
{
    int platform{2};

    if (platform = 4)
    {
        std::cout << "Use platform four\n";
    }
}
