#pragma once

#include "Consumable.hpp"

class HealingPotion final : public Consumable
{
private:
    static constexpr int HEAL_AMOUNT = 30;

public:
    std::string_view GetName() const override;
    std::string GetDescription() const override;
    bool Apply(Hero& hero, bool inBattle) const override;
    std::unique_ptr<Consumable> Clone() const override;
};
