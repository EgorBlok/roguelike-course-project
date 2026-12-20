#pragma once

#include <string>

enum class AbilityType
{
    eNone,
    eDodge,
    eCriticalHit
};

class EnemyAbility
{
private:
    AbilityType m_type{ AbilityType::eNone };
    int m_chance{ 0 };

public:
    EnemyAbility() = default;
    EnemyAbility(AbilityType type, int chance);

    bool TryDodge(int roll) const;
    int ModifyDamage(int damage, int roll) const;
    std::string Describe() const;
};
