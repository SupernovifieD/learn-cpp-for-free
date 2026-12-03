#include <iostream>
#include <random>

int rollFromSameSeed()
{
    std::mt19937 engine{std::mt19937::result_type{42}};
    std::uniform_int_distribution die{1, 6};
    return die(engine);
}

int main()
{
    int first{rollFromSameSeed()};
    int second{rollFromSameSeed()};
    int third{rollFromSameSeed()};

    std::cout << std::boolalpha;
    std::cout << "first " << true << '\n';
    std::cout << "second " << (second == first) << '\n';
    std::cout << "third " << (third == first) << '\n';
}
