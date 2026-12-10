#include "Boss.hpp"

Boss::Boss(std::string_view name, int maxHealth, int attack)
    : Enemy{ name, maxHealth, attack }
{}

int Boss::GetReward() const { return 50; }
std::string_view Boss::GetRole() const { return "Босс"; }

std::string Boss::Describe() const
{
    return "Босс: " + GetBaseInfo();
}

std::unique_ptr<BaseCharacter> Boss::Clone() const
{
    return std::make_unique<Boss>(*this);
}
