#ifndef COST_H
#define COST_H

inline constexpr int g_serviceFee{3};

inline int addFee(int price)
{
    return price + g_serviceFee;
}

#endif
