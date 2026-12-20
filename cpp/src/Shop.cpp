#include "Shop.hpp"

#include <utility>

void Shop::AddOffer(Loot loot, Coins price)
{
    m_offers.emplace_back(std::move(loot), price);
}

const std::vector<ShopOffer>& Shop::GetOffers() const
{
    return m_offers;
}

bool Shop::Buy(int index, Hero& hero, bool replace)
{
    if (index < 0 || index >= static_cast<int>(m_offers.size()))
    {
        return false;
    }
    if (!m_offers[index].Purchase(hero, replace))
    {
        return false;
    }
    m_offers.erase(m_offers.begin() + index);
    return true;
}
