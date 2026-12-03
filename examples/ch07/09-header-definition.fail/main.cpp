// expect-fail: the header defines the same non-inline function in two files
#include "cost.h"

int receiptTotal();

int main()
{
    return addFee(10) + receiptTotal();
}
