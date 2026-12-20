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
    m_id = ++s_createdCount;
}

BaseCharacter::BaseCharacter(const BaseCharacter& other)
    : BaseCharacter{ other.m_name, other.m_maxHealth, other.m_attack }
{
    m_health = other.m_health;
}

BaseCharacter& BaseCharacter::operator=(const BaseCharacter& other)
{
    // При присваивании персонаж сохраняет свой идентификатор.
    if (this != &other)
    {
        m_name = other.m_name;
        m_maxHealth = other.m_maxHealth;
        m_health = other.m_health;
        m_attack = other.m_attack;
    }
    return *this;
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

std::string BaseCharacter::GetBaseInfo() const
{
    return m_name + ", HP: " + std::to_string(m_health) + "/" + std::to_string(m_maxHealth)
        + ", атака: " + std::to_string(GetAttack());
}

bool BaseCharacter::IsAlive() const { return m_health > 0; }
std::string_view BaseCharacter::GetName() const { return m_name; }
int BaseCharacter::GetHealth() const { return m_health; }
int BaseCharacter::GetMaxHealth() const { return m_maxHealth; }
int BaseCharacter::GetAttack() const { return m_attack; }
int BaseCharacter::GetId() const { return m_id; }
int BaseCharacter::GetCreatedCount() { return s_createdCount; }

std::ostream& operator<<(std::ostream& out, const BaseCharacter& character)
{
    return out << character.Describe();
}
