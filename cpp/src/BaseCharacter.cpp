#include "BaseCharacter.hpp"
#include "GameRuleException.hpp"

#include <algorithm>
#include <ostream>

BaseCharacter::BaseCharacter(std::string_view name, int maxHealth, int attack)
    : m_name{ name.empty() ? "Без имени" : std::string{ name } }
    , m_maxHealth{ maxHealth }
    , m_health{ maxHealth }
    , m_attack{ attack }
{
    if (maxHealth <= 0 || attack <= 0)
    {
        throw GameRuleException{ "Здоровье и атака должны быть положительными" };
    }
}

void BaseCharacter::TakeDamage(int damage)
{
    if (!IsAlive() || damage <= 0)
    {
        throw GameRuleException{ "Нельзя нанести урон" };
    }
    m_health = std::max(0, m_health - damage);
}

void BaseCharacter::RestoreHealth(int amount)
{
    if (!IsAlive() || amount <= 0)
    {
        throw GameRuleException{ "Восстановление здоровья невозможно" };
    }
    m_health += std::min(amount, m_maxHealth - m_health);
}

bool BaseCharacter::TryDodge(int) const
{
    return false;
}

bool BaseCharacter::IsAlive() const { return m_health > 0; }
std::string_view BaseCharacter::GetName() const { return m_name; }
int BaseCharacter::GetHealth() const { return m_health; }
int BaseCharacter::GetMaxHealth() const { return m_maxHealth; }
int BaseCharacter::GetAttack() const { return m_attack; }

std::ostream& operator<<(std::ostream& out, const BaseCharacter& character)
{
    return out << character.Describe();
}
