#include "count.h"

namespace depot
{
int g_packageCount{2};

void receivePackage()
{
    ++g_packageCount;
}
} // namespace depot
