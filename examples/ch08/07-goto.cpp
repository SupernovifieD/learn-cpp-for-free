#include <iostream>

int main()
{
    bool labelReady{true};

    if (labelReady)
    {
        goto printResult;
    }

    std::cout << "Preparing label\n";

printResult:
    std::cout << "Label ready\n";
}
