#include "count.h"

#include <iostream>

int main()
{
    depot::receivePackage();
    std::cout << "Packages: " << depot::g_packageCount << '\n';
}
