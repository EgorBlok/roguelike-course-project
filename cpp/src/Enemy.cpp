#include "Enemy.hpp"
#include "GameRuleException.hpp"

#include <iostream>

Enemy::Enemy()
    : Enemy{ "Безымянный противник", 30, 5 }
{}

Enemy::Enemy(std::string_view name, int maxHealth, int attack)
    : BaseCharacter{ name, maxHealth, attack }
{}

int Enemy::Attack() const
{
    if (!IsAlive())
    {
        throw GameRuleException{ "Побеждённый враг не может атаковать" };
    }
    return GetAttack();
}

Enemy Enemy::ShallowCopy() const
{
    Enemy copy{ *this };
    copy.ShareHealthWith(*this);
    return copy;
}

int Enemy::GetReward() const { return 10; }
std::string_view Enemy::GetKind() const { return "Враг"; }
std::string_view Enemy::GetRole() const { return "Противник"; }

std::string Enemy::Describe() const
{
    return "Враг: " + GetBaseInfo();
}

std::unique_ptr<BaseCharacter> Enemy::Clone() const
{
    return std::make_unique<Enemy>(*this);
}

void Enemy::ShowInfo() const
{
    std::cout << Describe() << '\n';
}
