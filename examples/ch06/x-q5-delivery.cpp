#include <iostream>

int deliveryPrice(int parcelCount, bool isMember)
{
    int basePrice{parcelCount > 2 ? 6 : 8};
    int memberDiscount{isMember ? 2 : 0};
    return basePrice - memberDiscount;
}

int main()
{
    std::cout << "Four parcels for a member: " << deliveryPrice(4, true)
              << "\n";
    std::cout << "One parcel for a guest: " << deliveryPrice(1, false) << "\n";
    return 0;
}
