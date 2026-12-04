// expect-fail: the semicolon makes the if body empty
// passes-without: -Werror
#include <iostream>

int main()
{
    int parcelCount{2};

    // clang-format off: keep the mistaken semicolon beside the condition
    if (parcelCount > 0);
    // clang-format on
    {
        std::cout << "Parcels waiting\n";
    }
}
