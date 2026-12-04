// expect-fail: an if constexpr condition must be a constant expression
#include <iostream>

int main()
{
    bool compactLabels{};
    std::cin >> compactLabels;

    if constexpr (compactLabels)
    {
        return 0;
    }

    return 1;
}
