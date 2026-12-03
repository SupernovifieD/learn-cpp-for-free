#include "globals.h"

int g_taskCount{2};
extern const int g_taskLimit{5};

void addTask()
{
    ++g_taskCount;
}
