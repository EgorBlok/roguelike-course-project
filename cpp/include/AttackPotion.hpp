#pragma once

#include "Consumable.hpp"

class AttackPotion final : public Consumable
{
private:
    static constexpr int ATTACK_BONUS = 5;

public:
    std::string_view GetName() const override;
    std::string GetDescription() const override;
    bool Apply(Hero& hero, bool inBattle) const override;
    std::unique_ptr<Consumable> Clone() const override;
};
