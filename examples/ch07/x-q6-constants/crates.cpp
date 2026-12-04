#include "rates.h"

int crateCost(int crateCount)
{
    return crateCount * pricing::g_crateRate;
}
