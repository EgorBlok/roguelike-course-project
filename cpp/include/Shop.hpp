#pragma once

#include "ShopOffer.hpp"

#include <vector>

class Shop
{
private:
    std::vector<ShopOffer> m_offers{};

public:
    void AddOffer(Loot loot, Coins price);
    const std::vector<ShopOffer>& GetOffers() const;
    bool Buy(int index, Hero& hero, bool replace = false);
};
