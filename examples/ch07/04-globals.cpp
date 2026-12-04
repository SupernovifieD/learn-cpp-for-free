#include <iostream>

int g_visitorCount;
const int g_dailyLimit{3};

void recordVisit()
{
    ++g_visitorCount;
    std::cout << "Recorded visit: " << g_visitorCount << "\n";
}

int main()
{
    std::cout << "Initial count: " << g_visitorCount << "\n";
    recordVisit();
    recordVisit();
    std::cout << "Daily limit: " << g_dailyLimit << "\n";
    return 0;
}
