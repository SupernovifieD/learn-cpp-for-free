#include <iostream>

int main()
{
    int left{4};
    int right{6};
    int anotherFour{4};

    std::cout << std::boolalpha;
    std::cout << "4 < 6: " << (left < right) << "\n";
    std::cout << "4 > 6: " << (left > right) << "\n";
    std::cout << "4 <= 4: " << (left <= anotherFour) << "\n";
    std::cout << "6 >= 4: " << (right >= left) << "\n";
    std::cout << "4 == 6: " << (left == right) << "\n";
    std::cout << "4 != 6: " << (left != right) << "\n";
    std::cout << "0.1 + 0.2 == 0.3: " << (0.1 + 0.2 == 0.3) << "\n";
    std::cout << "2.0 == 2: " << (2.0 == 2) << "\n";
    return 0;
}
