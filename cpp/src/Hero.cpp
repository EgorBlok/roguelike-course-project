#include "Hero.hpp"
#include "GameRuleException.hpp"

#include <iostream>
#include <limits>
#include <random>
#include <utility>

Hero::Hero(std::string_view name, int maxHealth, int attack)
    : BaseCharacter{ name.empty() ? std::string_view{ "Безымянный герой" } : name,
                     maxHealth, attack }
{}

Hero& Hero::operator=(const Hero& other)
{
    if (this != &other)
    {
        Inventory inventory{ other.m_inventory };
        BaseCharacter::operator=(other);
        m_inventory = std::move(inventory);
        m_coins = other.m_coins;
        m_enemy = other.m_enemy;
    }
    return *this;
}

void Hero::Heal(int amount)
{
    if (!IsAlive() || amount <= 0 || GetHealth() == GetMaxHealth())
    {
        throw GameRuleException{ "Лечение невозможно" };
    }
    RestoreHealth(amount);
}

void Hero::AttackEnemy()
{
    static std::mt19937 generator{ std::random_device{}() };
    std::uniform_int_distribution<int> distribution{ 1, 100 };
    AttackEnemy(distribution(generator));
}

void Hero::AttackEnemy(int roll)
{
    if (!IsAlive())
    {
        throw GameRuleException{ "Погибший герой не может атаковать" };
    }
    const auto enemy = m_enemy.lock();
    if (!enemy || !enemy->IsAlive())
    {
        throw GameRuleException{ "Нет живого противника" };
    }
    if (roll < 1 || roll > 100)
    {
        throw GameRuleException{ "Результат проверки шанса должен быть от 1 до 100" };
    }

    int damage = GetAttack();
    if (const auto* talisman = m_inventory.GetActiveTalisman())
    {
        damage = talisman->ModifyDamage(damage, roll);
    }
    enemy->TakeDamage(damage);
    std::cout << GetName() << " атакует " << enemy->GetName()
              << ": " << damage << " урона";
    if (damage > GetAttack())
    {
        std::cout << " (критический удар)";
    }
    std::cout << ", HP врага: " << enemy->GetHealth() << '\n';
}

void Hero::SetEnemy(const std::shared_ptr<Enemy>& enemy)
{
    m_enemy = enemy;
}

void Hero::AddCoins(int amount)
{
    if (amount <= 0 || amount > std::numeric_limits<int>::max() - m_coins)
    {
        throw GameRuleException{ "Недопустимое количество монет" };
    }
    m_coins += amount;
}

int Hero::GetCoins() const { return m_coins; }
Inventory& Hero::GetInventory() { return m_inventory; }
const Inventory& Hero::GetInventory() const { return m_inventory; }
std::string_view Hero::GetRole() const { return "Герой"; }

std::string Hero::Describe() const
{
    return BaseCharacter::Describe() + ", монеты: " + std::to_string(m_coins);
}

std::unique_ptr<BaseCharacter> Hero::Clone() const
{
    return std::make_unique<Hero>(*this);
}

void Hero::ShowInfo() const
{
    std::cout << Describe() << '\n';
    m_inventory.ShowInfo();
}
