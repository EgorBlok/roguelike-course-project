#include "HealingPotion.hpp"
#include "Hero.hpp"

std::string_view HealingPotion::GetName() const
{
    return "Зелье лечения";
}

std::string HealingPotion::GetDescription() const
{
    return "восстанавливает до " + std::to_string(HEAL_AMOUNT) + " HP";
}

bool HealingPotion::Apply(Hero& hero, bool) const
{
    if (!hero.IsAlive() || hero.GetHealth() == hero.GetMaxHealth())
    {
        return false;
    }
    hero.Heal(HEAL_AMOUNT);
    return true;
}

std::unique_ptr<Consumable> HealingPotion::Clone() const
{
    return std::make_unique<HealingPotion>(*this);
}
