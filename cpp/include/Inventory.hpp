#pragma once

#include "ITalisman.hpp"

#include <array>
#include <memory>
#include <string>
#include <string_view>

class Inventory
{
private:
    static constexpr int MAX_ITEMS = 5;
    std::array<std::string, MAX_ITEMS> m_items{};
    int m_itemsCount{ 0 };
    std::unique_ptr<ITalisman> m_talisman{};

public:
    explicit Inventory(int initialItemsCount = 0);
    Inventory(const Inventory& other);
    Inventory& operator=(const Inventory& other);
    Inventory(Inventory&& other) noexcept;
    Inventory& operator=(Inventory&& other) noexcept;
    ~Inventory() noexcept = default;

    bool AddItem(std::string_view itemName);
    bool RemoveItem(std::string_view itemName);
    bool EquipTalisman(std::unique_ptr<ITalisman> talisman);

    void ShowInfo() const;
    int GetItemsCount() const;
    std::string_view GetTalisman() const;
    const ITalisman* GetActiveTalisman() const;
};
