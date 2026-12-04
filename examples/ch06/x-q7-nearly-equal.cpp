#include <algorithm>
#include <cmath>
#include <iostream>

bool nearlyEqual(double left, double right, double absoluteTolerance,
                 double relativeTolerance)
{
    double difference{std::abs(left - right)};
    double scale{std::max(std::abs(left), std::abs(right))};
    double allowance{std::max(absoluteTolerance, relativeTolerance * scale)};
    return difference <= allowance;
}

int main()
{
    std::cout << std::boolalpha;
    std::cout << "Near zero: "
              << nearlyEqual(0.0, 0.0000005, 0.000001, 0.000001) << "\n";
    std::cout << "Large values: "
              << nearlyEqual(1'000'000'000.0, 1'000'000'500.0, 0.000001,
                             0.000001)
              << "\n";
    std::cout << "Different values: "
              << nearlyEqual(10.0, 10.1, 0.000001, 0.000001) << "\n";
    return 0;
}
