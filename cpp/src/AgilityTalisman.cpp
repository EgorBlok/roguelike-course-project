#include "AgilityTalisman.hpp"

std::string_view AgilityTalisman::GetName() const
{
    return "Ловкость";
}

std::string AgilityTalisman::GetDescription() const
{
    return "шанс уклонения " + std::to_string(DODGE_CHANCE) + "%";
}

bool AgilityTalisman::TryDodge(int roll) const
{
    return roll <= DODGE_CHANCE;
}

std::unique_ptr<ITalisman> AgilityTalisman::Clone() const
{
    return std::make_unique<AgilityTalisman>(*this);
}
