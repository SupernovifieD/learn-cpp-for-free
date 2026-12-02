#include <iostream>

bool mayOpen(bool hasBadge, bool codeAccepted, bool alarmActive)
{
    return (hasBadge || codeAccepted) && !alarmActive;
}

int main()
{
    std::cout << std::boolalpha;
    std::cout << "Badge, no alarm: " << mayOpen(true, false, false) << "\n";
    std::cout << "Code, alarm: " << mayOpen(false, true, true) << "\n";
    std::cout << "No credential: " << mayOpen(false, false, false) << "\n";
    return 0;
}
