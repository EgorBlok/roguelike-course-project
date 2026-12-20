#include "Inventory.hpp"

#include <iostream>
#include <utility>

Inventory::Inventory(const Inventory& other)
{
    for (const auto& item : other.m_items)
    {
        m_items.push_back(item->Clone());
    }
    if (other.m_talisman)
    {
        m_talisman = other.m_talisman->Clone();
    }
}

Inventory& Inventory::operator=(const Inventory& other)
{
    if (this != &other)
    {
        Inventory copy{ other };
        *this = std::move(copy);
    }
    return *this;
}

bool Inventory::HasSpace() const
{
    return GetItemsCount() < MAX_ITEMS;
}

bool Inventory::AddItem(std::unique_ptr<Consumable>&& item)
{
    if (!item || !HasSpace())
    {
        return false;
    }
    m_items.push_back(std::move(item));
    return true;
}

bool Inventory::UseItem(int index, Hero& hero, bool inBattle)
{
    if (index < 0 || index >= GetItemsCount())
    {
        return false;
    }

    // Не тратим зелье, если его эффект нельзя применить.
    if (!m_items[index]->Apply(hero, inBattle))
    {
        return false;
    }
    m_items.erase(m_items.begin() + index);
    return true;
}

bool Inventory::EquipTalisman(std::unique_ptr<ITalisman>&& talisman, bool replace)
{
    if (!talisman || (m_talisman && !replace))
    {
        return false;
    }
    m_talisman = std::move(talisman);
    return true;
}

void Inventory::ShowInfo() const
{
    std::cout << "Предметы: " << GetItemsCount() << '/' << MAX_ITEMS << '\n';
    for (int i = 0; i < GetItemsCount(); ++i)
    {
        std::cout << '[' << i + 1 << "] " << *m_items[i] << '\n';
    }

    std::cout << "Талисман: ";
    if (m_talisman)
    {
        std::cout << *m_talisman << '\n';
    }
    else
    {
        std::cout << "отсутствует\n";
    }
}

int Inventory::GetItemsCount() const
{
    return static_cast<int>(m_items.size());
}

const ITalisman* Inventory::GetActiveTalisman() const
{
    return m_talisman.get();
}
