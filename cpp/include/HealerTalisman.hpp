#pragma once

#include "ITalisman.hpp"

class HealerTalisman final : public ITalisman
{
private:
    static constexpr int HEAL_AMOUNT = 15;

public:
    ~HealerTalisman() noexcept override = default;
    std::string_view GetName() const override;
    int ModifyDamage(int damage, int roll) const override;
    void OnVictory(Hero& hero) const override;
    std::unique_ptr<ITalisman> Clone() const override;
};
