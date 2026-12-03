#include "rates.h"

int labelCost(int labelCount)
{
    return labelCount * pricing::g_labelRate;
}
