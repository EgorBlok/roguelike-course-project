#pragma once

#include "Consumable.hpp"
#include "ITalisman.hpp"

#include <memory>
#include <vector>

class Inventory
{
private:
    static constexpr int MAX_ITEMS = 5;
    std::vector<std::unique_ptr<Consumable>> m_items{};
    std::unique_ptr<ITalisman> m_talisman{};

public:
    Inventory() = default;
    Inventory(const Inventory& other);
    Inventory& operator=(const Inventory& other);
    Inventory(Inventory&& other) noexcept = default;
    Inventory& operator=(Inventory&& other) noexcept = default;

    bool HasSpace() const;
    bool AddItem(std::unique_ptr<Consumable>&& item);
    bool UseItem(int index, Hero& hero, bool inBattle);
    bool EquipTalisman(std::unique_ptr<ITalisman>&& talisman, bool replace = false);

    void ShowInfo() const;
    int GetItemsCount() const;
    const ITalisman* GetActiveTalisman() const;
};
