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
    for (int i = 0; i < initialItemsCount; ++i)
    {
        AddItem("Начальный предмет");
    }
}

Inventory::Inventory(const Inventory& other)
    : m_items{ other.m_items }
    , m_itemsCount{ other.m_itemsCount }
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
    , m_itemsCount{ std::exchange(other.m_itemsCount, 0) }
    , m_talisman{ std::move(other.m_talisman) }
{}

Inventory& Inventory::operator=(Inventory&& other) noexcept
{
    if (this != &other)
    {
        m_items = std::move(other.m_items);
        m_itemsCount = std::exchange(other.m_itemsCount, 0);
        m_talisman = std::move(other.m_talisman);
    }
    return *this;
}

bool Inventory::AddItem(std::string_view itemName)
{
    if (itemName.empty())
    {
        throw GameRuleException{ "Название предмета не может быть пустым" };
    }
    if (m_itemsCount >= MAX_ITEMS)
    {
        throw GameRuleException{ "Инвентарь заполнен (5 предметов)" };
    }
    m_items[m_itemsCount] = itemName;
    ++m_itemsCount;
    return true;
}

bool Inventory::RemoveItem(std::string_view itemName)
{
    for (int i = 0; i < m_itemsCount; ++i)
    {
        if (m_items[i] == itemName)
        {
            for (int j = i; j < m_itemsCount - 1; ++j)
            {
                m_items[j] = std::move(m_items[j + 1]);
            }

            --m_itemsCount;
            m_items[m_itemsCount].clear();
            return true;
        }
    }

    throw GameRuleException{
        "Предмет отсутствует в инвентаре"
    };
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
    std::cout << "Предметы: " << m_itemsCount << '/' << MAX_ITEMS << '\n';
    for (int i = 0; i < m_itemsCount; ++i)
    {
        std::cout << i + 1 << ". " << m_items[i] << '\n';
    }
    std::cout << "Талисман: " << (m_talisman ? GetTalisman() : "отсутствует") << '\n';
}

int Inventory::GetItemsCount() const { return m_itemsCount; }

std::string_view Inventory::GetTalisman() const
{
    return m_talisman ? m_talisman->GetName() : std::string_view{};
}

const ITalisman* Inventory::GetActiveTalisman() const
{
    return m_talisman.get();
}
