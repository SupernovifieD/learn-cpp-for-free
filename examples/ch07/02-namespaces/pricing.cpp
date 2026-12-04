#include "pricing.h"

namespace pricing
{
int basePrice()
{
    return 40;
}
} // namespace pricing

namespace pricing::regional
{
int addTax(int price)
{
    return price + 5;
}
} // namespace pricing::regional
