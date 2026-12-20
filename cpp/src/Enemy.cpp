#include "Enemy.hpp"

#include <iostream>

Enemy::Enemy(std::string_view name, int maxHealth, int attack, EnemyAbility ability)
    : BaseCharacter{ name, maxHealth, attack }
    , m_ability{ ability }
{}

int Enemy::CalculateAttack(int roll) const
{
    return m_ability.ModifyDamage(GetAttack(), roll);
}

bool Enemy::TryDodge(int roll) const
{
    return m_ability.TryDodge(roll);
}

int Enemy::GetReward() const
{
    return 10;
}

std::string_view Enemy::GetRole() const
{
    return "Противник";
}

std::string Enemy::Describe() const
{
    return std::string{ GetRole() } + ": " + GetBaseInfo() + ", " + m_ability.Describe();
}

std::unique_ptr<BaseCharacter> Enemy::Clone() const
{
    return std::make_unique<Enemy>(*this);
}

void Enemy::ShowInfo() const
{
    std::cout << Describe() << '\n';
}
