#include "HealerTalisman.hpp"
#include "Hero.hpp"

std::string_view HealerTalisman::GetName() const { return "Лекарь"; }

std::string HealerTalisman::GetDescription() const
{
    return "восстанавливает до " + std::to_string(HEAL_AMOUNT) + " HP после победы";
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
