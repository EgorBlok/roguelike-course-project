#include "HealerTalisman.hpp"
#include "Hero.hpp"

std::string_view HealerTalisman::GetName() const { return "Лекарь"; }

int HealerTalisman::ModifyDamage(int damage, int) const
{
    return damage;
}

void HealerTalisman::OnVictory(Hero& hero) const
{
    if (hero.IsAlive() && hero.GetHealth() < hero.GetMaxHealth())
    {
        hero.Heal(HEAL_AMOUNT);
    }
}

std::unique_ptr<ITalisman> HealerTalisman::Clone() const
{
    return std::make_unique<HealerTalisman>(*this);
}
