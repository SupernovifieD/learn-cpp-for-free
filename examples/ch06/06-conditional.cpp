#include <iostream>

int main()
{
    constexpr bool expressDelivery{true};
    constexpr int standardDays{5};
    constexpr int expressDays{2};
    constexpr int deliveryDays{expressDelivery ? expressDays : standardDays};

    int parcelCount{4};
    int pricePerParcel{parcelCount > 2 ? 6 : 8};

    std::cout << "Delivery days: " << deliveryDays << "\n";
    std::cout << "Price per parcel: " << pricePerParcel << "\n";
    return 0;
}
