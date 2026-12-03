// expect-fail: two using-directives make the unqualified variable ambiguous
namespace east
{
int rate{4};
}

namespace west
{
int rate{7};
}

int main()
{
    using namespace east;
    using namespace west;
    return rate;
}
