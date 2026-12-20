#include "RoomEvent.hpp"
#include "AgilityTalisman.hpp"
#include "AttackPotion.hpp"
#include "BerserkerTalisman.hpp"
#include "HealerTalisman.hpp"
#include "HealingPotion.hpp"

#include <random>

Loot CreateRandomLoot()
{
    static std::mt19937 generator{ std::random_device{}() };
    std::uniform_int_distribution<int> choice{ 1, 5 };

    switch (choice(generator))
    {
        case 1: return std::make_unique<HealingPotion>();
        case 2: return std::make_unique<AttackPotion>();
        case 3: return std::make_unique<HealerTalisman>();
        case 4: return std::make_unique<BerserkerTalisman>();
        default: return std::make_unique<AgilityTalisman>();
    }
}

Shop CreateShop()
{
    Shop shop;
    shop.AddOffer(std::make_unique<HealingPotion>(), Coins{ 5 });
    shop.AddOffer(std::make_unique<HealingPotion>(), Coins{ 5 });
    shop.AddOffer(std::make_unique<AttackPotion>(), Coins{ 10 });
    shop.AddOffer(std::make_unique<HealerTalisman>(), Coins{ 15 });
    shop.AddOffer(std::make_unique<BerserkerTalisman>(), Coins{ 15 });
    shop.AddOffer(std::make_unique<AgilityTalisman>(), Coins{ 15 });
    return shop;
}
