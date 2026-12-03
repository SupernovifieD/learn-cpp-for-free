#include <iostream>

namespace audio
{
namespace v1
{
int adjustedLevel(int level)
{
    return level + 1;
}
} // namespace v1

inline namespace v2
{
int adjustedLevel(int level)
{
    return level + 2;
}
} // namespace v2
} // namespace audio

int main()
{
    std::cout << "Default version: " << audio::adjustedLevel(5) << '\n';
    std::cout << "Version 1: " << audio::v1::adjustedLevel(5) << '\n';
    return 0;
}
