#include "ShopOffer.hpp"
#include "GameRuleException.hpp"
#include "Hero.hpp"

#include <utility>

ShopOffer::ShopOffer(Loot loot, Coins price)
    : m_loot{ std::move(loot) }
    , m_price{ price }
{
    if (!GetItem(m_loot) || price.GetAmount() == 0)
    {
        throw GameRuleException{ "Для продажи нужны предмет и положительная цена" };
    }
}

const Loot& ShopOffer::GetLoot() const
{
    return m_loot;
}

Coins ShopOffer::GetPrice() const
{
    return m_price;
}

bool ShopOffer::CanPurchase(const Hero& hero, bool replace) const
{
    return hero.IsAlive() && hero.CanAfford(m_price)
        && hero.GetInventory().CanAccept(m_loot, replace);
}

bool ShopOffer::Purchase(Hero& hero, bool replace)
{
    if (!CanPurchase(hero, replace))
    {
        return false;
    }

    // Списываем монеты только после успешной передачи товара.
    if (!hero.GetInventory().AcceptItem(m_loot, replace))
    {
        return false;
    }
    return hero.SpendCoins(m_price);
}
