#include <iostream>

int main()
{
    for (int parcel{1}; parcel <= 5; ++parcel)
    {
        if (parcel == 4)
        {
            std::cout << "Blocked at parcel " << parcel << '\n';
            break;
        }

        std::cout << "Loaded parcel " << parcel << '\n';
    }

    std::cout << "Dispatching load\n";
}
