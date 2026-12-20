#pragma once

#include "Consumable.hpp"
#include "ITalisman.hpp"

#include <memory>
#include <variant>

// Находка и товар в магазине могут занимать один из двух слотов инвентаря.
using Loot = std::variant<std::unique_ptr<Consumable>, std::unique_ptr<ITalisman>>;

inline const Item* GetItem(const Loot& loot)
{
    return std::visit([](const auto& item) -> const Item*
    {
        return item.get();
    }, loot);
}

inline bool IsTalisman(const Loot& loot)
{
    return std::holds_alternative<std::unique_ptr<ITalisman>>(loot);
}
