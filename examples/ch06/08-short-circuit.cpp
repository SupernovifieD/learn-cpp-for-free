#include <iostream>

bool inspectRight(bool value)
{
    std::cout << "Right side checked: " << value << "\n";
    return value;
}

int main()
{
    std::cout << std::boolalpha;

    bool andResult{false && inspectRight(true)};
    std::cout << "False AND result: " << andResult << "\n";

    bool orResult{true || inspectRight(false)};
    std::cout << "True OR result: " << orResult << "\n";

    bool neededResult{false || inspectRight(true)};
    std::cout << "Needed OR result: " << neededResult << "\n";
    return 0;
}
