#include <algorithm>
#include <cmath>
#include <iostream>

bool nearlyEqualAbsolute(double left, double right, double tolerance)
{
    return std::abs(left - right) <= tolerance;
}

bool nearlyEqualRelative(double left, double right, double tolerance)
{
    double scale{std::max(std::abs(left), std::abs(right))};
    return std::abs(left - right) <= scale * tolerance;
}

int main()
{
    constexpr double tolerance{0.000001};

    std::cout << std::boolalpha;
    std::cout << "near-one " << nearlyEqualAbsolute(1.0, 1.0000005, tolerance)
              << ' ' << nearlyEqualRelative(1.0, 1.0000005, tolerance) << "\n";
    std::cout << "large-scale "
              << nearlyEqualAbsolute(1'000'000'000.0, 1'000'000'500.0,
                                     tolerance)
              << ' '
              << nearlyEqualRelative(1'000'000'000.0, 1'000'000'500.0,
                                     tolerance)
              << "\n";
    std::cout << "near-zero " << nearlyEqualAbsolute(0.0, 0.0000005, tolerance)
              << ' ' << nearlyEqualRelative(0.0, 0.0000005, tolerance) << "\n";
    return 0;
}
