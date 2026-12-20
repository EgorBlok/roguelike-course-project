#include "EnemyAbility.hpp"
#include "GameRuleException.hpp"

#include <limits>

EnemyAbility::EnemyAbility(AbilityType type, int chance)
    : m_type{ type }
    , m_chance{ chance }
{
    if (chance < 0 || chance > 100)
    {
        throw GameRuleException{ "Шанс способности должен быть от 0 до 100%" };
    }
}

bool EnemyAbility::TryDodge(int roll) const
{
    return m_type == AbilityType::eDodge && roll <= m_chance;
}

int EnemyAbility::ModifyDamage(int damage, int roll) const
{
    if (m_type != AbilityType::eCriticalHit || roll > m_chance)
    {
        return damage;
    }

    if (damage > std::numeric_limits<int>::max() / 2)
    {
        return std::numeric_limits<int>::max();
    }
    return damage * 2;
}

std::string EnemyAbility::Describe() const
{
    if (m_type == AbilityType::eDodge)
    {
        return "уклонение " + std::to_string(m_chance) + "%";
    }
    if (m_type == AbilityType::eCriticalHit)
    {
        return "двойной урон " + std::to_string(m_chance) + "%";
    }
    return "без способностей";
}
