#include "Boss.hpp"

Boss::Boss(std::string_view name, int maxHealth, int attack)
    : Enemy{ name, maxHealth, attack, EnemyAbility{ AbilityType::eCriticalHit, 25 } }
{}

int Boss::GetReward() const
{
    return 50;
}

std::string_view Boss::GetRole() const
{
    return "Босс";
}

std::unique_ptr<BaseCharacter> Boss::Clone() const
{
    return std::make_unique<Boss>(*this);
}
