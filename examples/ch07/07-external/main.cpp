#include "globals.h"

#include <iostream>

int main()
{
    std::cout << "Before: " << g_taskCount << "\n";
    addTask();
    std::cout << "After: " << g_taskCount << "\n";
    std::cout << "Limit: " << g_taskLimit << "\n";
    return 0;
}
