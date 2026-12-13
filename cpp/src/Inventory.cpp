#include "Inventory.hpp"
#include "GameRuleException.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

Inventory::Inventory(int initialItemsCount)
{
    if (initialItemsCount < 0 || initialItemsCount > MAX_ITEMS)
    {
        throw GameRuleException{ "Недопустимый размер инвентаря" };
    }
    m_items.assign(initialItemsCount, "Начальный предмет");
}

Inventory::Inventory(const Inventory& other)
    : m_items{ other.m_items }
    , m_talisman{ other.m_talisman ? other.m_talisman->Clone() : nullptr }
{}

Inventory& Inventory::operator=(const Inventory& other)
{
    if (this != &other)
    {
        Inventory copy{ other };
        *this = std::move(copy);
    }
    return *this;
}

Inventory::Inventory(Inventory&& other) noexcept
    : m_items{ std::move(other.m_items) }
    , m_talisman{ std::move(other.m_talisman) }
{
    other.m_items.clear();
}

Inventory& Inventory::operator=(Inventory&& other) noexcept
{
    if (this != &other)
    {
        m_items = std::move(other.m_items);
        m_talisman = std::move(other.m_talisman);
        other.m_items.clear();
    }
    return *this;
}

bool Inventory::AddItem(std::string_view itemName)
{
    if (itemName.empty())
    {
        throw GameRuleException{ "Название предмета не может быть пустым" };
    }
    if (m_items.size() >= MAX_ITEMS)
    {
        throw GameRuleException{ "Инвентарь заполнен (5 предметов)" };
    }
    m_items.emplace_back(itemName);
    return true;
}

bool Inventory::RemoveItem(std::string_view itemName)
{
    const auto found = std::ranges::find(m_items, itemName);
    if (found == m_items.end())
    {
        throw GameRuleException{ "Предмет отсутствует в инвентаре" };
    }
    m_items.erase(found);
    return true;
}

bool Inventory::EquipTalisman(std::unique_ptr<ITalisman> talisman)
{
    if (!talisman)
    {
        throw GameRuleException{ "Нельзя экипировать пустой талисман" };
    }
    m_talisman = std::move(talisman);
    return true;
}

void Inventory::ShowInfo() const
{
    std::cout << "Предметы: " << m_items.size() << '/' << MAX_ITEMS << '\n';
    int index = 0;
    std::ranges::for_each(m_items, [&index](const auto& item)
    {
        std::cout << ++index << ". " << item << '\n';
    });
    std::cout << "Талисман: " << (m_talisman ? GetTalisman() : "отсутствует") << '\n';
}

int Inventory::GetItemsCount() const
{
    return static_cast<int>(m_items.size());
}

std::string_view Inventory::GetTalisman() const
{
    return m_talisman ? m_talisman->GetName() : std::string_view{};
}

const ITalisman* Inventory::GetActiveTalisman() const
{
    return m_talisman.get();
}
