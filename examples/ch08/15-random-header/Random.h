#ifndef RANDOM_H
#define RANDOM_H

#include <chrono>
#include <random>

namespace chance
{
inline std::mt19937 makeEngine()
{
    std::random_device device{};
    std::seed_seq seed{
        static_cast<std::seed_seq::result_type>(device()),
        static_cast<std::seed_seq::result_type>(device()),
        static_cast<std::seed_seq::result_type>(
            std::chrono::steady_clock::now().time_since_epoch().count()),
    };

    return std::mt19937{seed};
}

inline std::mt19937 g_engine{makeEngine()};

inline int between(int minimum, int maximum)
{
    std::uniform_int_distribution range{minimum, maximum};
    return range(g_engine);
}
} // namespace chance

#endif
