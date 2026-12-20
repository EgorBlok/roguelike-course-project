#include "BerserkerTalisman.hpp"

#include <limits>

std::string_view BerserkerTalisman::GetName() const { return "Берсерк"; }

int BerserkerTalisman::ModifyDamage(int damage, int roll) const
{
    if (roll > CRIT_CHANCE)
    {
        return damage;
    }
    if (damage > std::numeric_limits<int>::max() / CRIT_MULTIPLIER)
    {
        return std::numeric_limits<int>::max();
    }
    return damage * CRIT_MULTIPLIER;
}

std::string BerserkerTalisman::GetDescription() const
{
    return "шанс двойного урона " + std::to_string(CRIT_CHANCE) + "%";
}

std::unique_ptr<ITalisman> BerserkerTalisman::Clone() const
{
    return std::make_unique<BerserkerTalisman>(*this);
}
