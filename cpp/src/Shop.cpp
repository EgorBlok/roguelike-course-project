#include "Shop.hpp"
#include "GameRuleException.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

void Shop::AddOffer(std::string_view name, Coins price)
{
    if (name.empty())
    {
        throw GameRuleException{ "Название предложения не может быть пустым" };
    }
    const auto found = m_prices.find(name);
    if (found != m_prices.end() && found->second != price)
    {
        throw GameRuleException{ "Для товара уже задана другая цена" };
    }
    m_prices.try_emplace(std::string{ name }, price);
    m_offers.emplace_back(name);
}

bool Shop::RemoveOffer(std::string_view name)
{
    const auto found = std::ranges::find(m_offers, name);
    if (found == m_offers.end())
    {
        return false;
    }
    m_offers.erase(found);
    return true;
}

Coins Shop::GetPrice(std::string_view name) const
{
    const auto found = m_prices.find(name);
    if (found == m_prices.end())
    {
        throw GameRuleException{ "Цена товара не найдена" };
    }
    return m_priceRule(found->second);
}

bool Shop::HasAffordableOffer(Coins budget) const
{
    return std::ranges::any_of(m_offers, [this, budget](const auto& name)
    {
        return GetPrice(name) <= budget;
    });
}

void Shop::SetPriceRule(std::function<Coins(Coins)> rule)
{
    if (!rule)
    {
        throw GameRuleException{ "Правило расчёта цены не задано" };
    }
    m_priceRule = std::move(rule);
}

const std::list<std::string>& Shop::GetOffers() const
{
    return m_offers;
}

void Shop::ShowPrices() const
{
    std::ranges::for_each(m_prices, [this](const auto& entry)
    {
        std::cout << entry.first << ": " << GetPrice(entry.first) << '\n';
    });
}
