#include "BaseCharacter.hpp"
#include "GameRuleException.hpp"

#include <algorithm>
#include <utility>
#include <ostream>

int BaseCharacter::NextId()
{
    return ++s_createdCount;
}

BaseCharacter::BaseCharacter(std::string_view name, int maxHealth, int attack)
    : m_name{ name.empty() ? "Без имени" : std::string{ name } }
    , m_attack{ attack }
{
    if (maxHealth <= 0 || attack <= 0)
    {
        throw GameRuleException{ "Здоровье и атака должны быть положительными" };
    }

    m_healthState = std::make_shared<HealthState>(HealthState{ maxHealth, maxHealth });
    m_id = NextId();
}

BaseCharacter::BaseCharacter(const BaseCharacter& other)
    : m_name{ other.m_name }
    , m_healthState{ other.m_healthState
        ? std::make_shared<HealthState>(*other.m_healthState) : nullptr }
    , m_attack{ other.m_attack }
{
    m_id = NextId();
}

BaseCharacter::BaseCharacter(BaseCharacter&& other) noexcept
    : m_id{ NextId() }
    , m_name{ std::move(other.m_name) }
    , m_healthState{ std::move(other.m_healthState) }
    , m_attack{ other.m_attack }
{}

BaseCharacter& BaseCharacter::operator=(const BaseCharacter& other)
{
    if (this != &other)
    {
        auto newHealthState = other.m_healthState
            ? std::make_shared<HealthState>(*other.m_healthState) : nullptr;
        m_name = other.m_name;
        m_healthState = std::move(newHealthState);
        m_attack = other.m_attack;
    }
    return *this;
}

BaseCharacter& BaseCharacter::operator=(BaseCharacter&& other) noexcept
{
    if (this != &other)
    {
        m_name = std::move(other.m_name);
        m_healthState = std::move(other.m_healthState);
        m_attack = other.m_attack;
    }
    return *this;
}

void BaseCharacter::TakeDamage(int damage)
{
    if (!IsAlive())
    {
        throw GameRuleException{ "Персонаж уже побеждён" };
    }
    if (damage <= 0)
    {
        throw GameRuleException{ "Урон должен быть положительным" };
    }
    m_healthState->health = std::max(0, GetHealth() - damage);
}

void BaseCharacter::RestoreHealth(int amount)
{
    if (!IsAlive() || amount <= 0)
    {
        throw GameRuleException{ "Восстановление здоровья невозможно" };
    }
    m_healthState->health += std::min(amount, GetMaxHealth() - GetHealth());
}

void BaseCharacter::ShareHealthWith(const BaseCharacter& other)
{
    m_healthState = other.m_healthState;
}

std::string BaseCharacter::GetBaseInfo() const
{
    return "Имя: " + m_name + ", HP: " + std::to_string(GetHealth())
        + "/" + std::to_string(GetMaxHealth())
        + ", атака: " + std::to_string(m_attack);
}

bool BaseCharacter::IsAlive() const { return GetHealth() > 0; }
std::string_view BaseCharacter::GetName() const { return m_name; }
int BaseCharacter::GetHealth() const { return m_healthState ? m_healthState->health : 0; }
int BaseCharacter::GetMaxHealth() const { return m_healthState ? m_healthState->maxHealth : 0; }
int BaseCharacter::GetAttack() const { return m_attack; }
int BaseCharacter::GetId() const { return m_id; }
int BaseCharacter::GetCreatedCount() { return s_createdCount; }
std::string_view BaseCharacter::GetKind() const { return "Персонаж"; }

std::string BaseCharacter::Describe() const
{
    return "Персонаж №" + std::to_string(m_id) + ": " + GetBaseInfo();
}

std::ostream& operator<<(
    std::ostream& out,
    const BaseCharacter& character)
{
    return out << character.Describe();
}