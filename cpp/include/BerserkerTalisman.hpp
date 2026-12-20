#pragma once

#include "ITalisman.hpp"

class BerserkerTalisman final : public ITalisman
{
private:
    static constexpr int CRIT_CHANCE = 30;
    static constexpr int CRIT_MULTIPLIER = 2;

public:
    ~BerserkerTalisman() noexcept override = default;
    std::string_view GetName() const override;
    int ModifyDamage(int damage, int roll) const override;
    std::string GetDescription() const override;
    std::unique_ptr<ITalisman> Clone() const override;
};
