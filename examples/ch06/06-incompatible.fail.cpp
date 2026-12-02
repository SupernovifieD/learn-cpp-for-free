// expect-fail: the two result operands have incompatible types
#include <string>

int main()
{
    constexpr bool useNumber{true};
    int result{useNumber ? 3 : std::string{"three"}};
    return result;
}
