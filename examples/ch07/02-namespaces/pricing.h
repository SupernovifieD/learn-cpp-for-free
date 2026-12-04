#ifndef PRICING_H
#define PRICING_H

namespace pricing
{
int basePrice();

namespace regional
{
int addTax(int price);
}
} // namespace pricing

#endif
