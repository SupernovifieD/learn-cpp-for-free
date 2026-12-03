// expect-fail: goto may not jump into parcelCount's initialized scope
#include <iostream>

int main()
{
    goto printCount;

    int parcelCount{3};

printCount:
    std::cout << parcelCount << '\n';
}
