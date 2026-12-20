#pragma once

#include "Coins.hpp"
#include "Loot.hpp"

class Hero;

class ShopOffer
{
private:
    Loot m_loot;
    Coins m_price;

public:
    ShopOffer(Loot loot, Coins price);

    const Loot& GetLoot() const;
    Coins GetPrice() const;
    bool CanPurchase(const Hero& hero, bool replace = false) const;
    bool Purchase(Hero& hero, bool replace = false);
};
