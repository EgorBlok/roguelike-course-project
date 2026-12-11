#pragma once

#include "Coins.hpp"

#include <functional>
#include <list>
#include <map>
#include <string>
#include <string_view>

class Shop
{
private:
    std::map<std::string, Coins, std::less<>> m_prices{};
    std::list<std::string> m_offers{};
    std::function<Coins(Coins)> m_priceRule{
        [](Coins price) { return price; }
    };

public:
    void AddOffer(std::string_view name, Coins price);
    bool RemoveOffer(std::string_view name);
    Coins GetPrice(std::string_view name) const;
    bool HasAffordableOffer(Coins budget) const;
    void SetPriceRule(std::function<Coins(Coins)> rule);
    const std::list<std::string>& GetOffers() const;
    void ShowPrices() const;
};
