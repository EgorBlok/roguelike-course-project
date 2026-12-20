#include "AttackPotion.hpp"
#include "Hero.hpp"

std::string_view AttackPotion::GetName() const
{
    return "Зелье силы";
}

std::string AttackPotion::GetDescription() const
{
    return "+" + std::to_string(ATTACK_BONUS) + " к атаке до конца боя";
}

bool AttackPotion::Apply(Hero& hero, bool inBattle) const
{
    if (!inBattle || !hero.IsAlive())
    {
        return false;
    }
    hero.BoostAttack(ATTACK_BONUS);
    return true;
}

std::unique_ptr<Consumable> AttackPotion::Clone() const
{
    return std::make_unique<AttackPotion>(*this);
}
