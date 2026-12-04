#include <chrono>
#include <iostream>
#include <random>

int main()
{
    std::random_device device{};
    std::seed_seq seed{
        static_cast<std::seed_seq::result_type>(device()),
        static_cast<std::seed_seq::result_type>(device()),
        static_cast<std::seed_seq::result_type>(
            std::chrono::steady_clock::now().time_since_epoch().count()),
    };
    std::mt19937 engine{seed};
    std::uniform_int_distribution bay{10, 12};

    std::cout << "First bay: " << bay(engine) << '\n';
    std::cout << "Second bay: " << bay(engine) << '\n';
}
