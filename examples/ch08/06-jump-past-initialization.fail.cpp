// expect-fail: case 2 jumps into parcelCount's initialized scope
#include <iostream>

int main()
{
    int route{2};

    switch (route)
    {
        case 1:
            int parcelCount{3};
            std::cout << parcelCount << '\n';
            break;
        case 2:
            std::cout << "Direct route\n";
            break;
        default:
            break;
    }
}
