#include <iostream>

namespace protocol
{
namespace v1
{
int frameSize()
{
    return 32;
}
} // namespace v1

inline namespace v2
{
int frameSize()
{
    return 48;
}
} // namespace v2
} // namespace protocol

int main()
{
    std::cout << "Default: " << protocol::frameSize() << '\n';
    std::cout << "Legacy: " << protocol::v1::frameSize() << '\n';
}
