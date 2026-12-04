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
    std::uniform_int_distribution die{1, 6};

    int faceOne{};
    int faceTwo{};
    int faceThree{};
    int faceFour{};
    int faceFive{};
    int faceSix{};

    for (int roll{}; roll < 600; ++roll)
    {
        switch (die(engine))
        {
            case 1:
                ++faceOne;
                break;
            case 2:
                ++faceTwo;
                break;
            case 3:
                ++faceThree;
                break;
            case 4:
                ++faceFour;
                break;
            case 5:
                ++faceFive;
                break;
            case 6:
                ++faceSix;
                break;
        }
    }

    std::cout << "1 " << faceOne << '\n';
    std::cout << "2 " << faceTwo << '\n';
    std::cout << "3 " << faceThree << '\n';
    std::cout << "4 " << faceFour << '\n';
    std::cout << "5 " << faceFive << '\n';
    std::cout << "6 " << faceSix << '\n';
}
