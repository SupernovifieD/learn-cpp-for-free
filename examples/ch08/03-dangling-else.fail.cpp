// expect-fail: braces are needed to make the intended outer else unambiguous
// passes-without: -Werror
#include <iostream>

int main()
{
    bool signedIn{true};
    bool isEditor{false};

    if (signedIn)
        if (isEditor)
            std::cout << "Edit tools\n";
        else
            std::cout << "Sign in\n";
}
