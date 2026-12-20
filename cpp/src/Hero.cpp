#include "Hero.hpp"
#include "GameRuleException.hpp"

#include <iostream>
#include <limits>

Hero::Hero(std::string_view name, int maxHealth, int attack)
    : BaseCharacter{ name.empty() ? std::string_view{ "Безымянный герой" } : name,
                     maxHealth, attack }
{}

int Hero::GetAttack() const
{
    return BaseCharacter::GetAttack() + m_attackBonus;
}

int Hero::CalculateAttack(int roll) const
{
    const auto* talisman = m_inventory.GetActiveTalisman();
    if (talisman)
    {
        return talisman->ModifyDamage(GetAttack(), roll);
    }
    return GetAttack();
}

bool Hero::TryDodge(int roll) const
{
    const auto* talisman = m_inventory.GetActiveTalisman();
    return talisman && talisman->TryDodge(roll);
}

void Hero::BoostAttack(int amount)
{
    if (amount <= 0 || amount > std::numeric_limits<int>::max() - GetAttack())
    {
        throw GameRuleException{ "Недопустимый бонус к атаке" };
    }
    m_attackBonus += amount;
}

void Hero::ResetAttackBonus()
{
    m_attackBonus = 0;
}

bool Hero::UseItem(int index, bool inBattle)
{
    return m_inventory.UseItem(index, *this, inBattle);
}

void Hero::Heal(int amount)
{
    if (GetHealth() == GetMaxHealth())
    {
        throw GameRuleException{ "Здоровье уже полное" };
    }
    RestoreHealth(amount);
}

void Hero::OnVictory()
{
    const auto* talisman = m_inventory.GetActiveTalisman();
    if (talisman)
    {
        talisman->OnVictory(*this);
    }
}

void Hero::AddCoins(int amount)
{
    if (amount <= 0)
    {
        throw GameRuleException{ "Недопустимое количество монет" };
    }
    m_coins += Coins{ amount };
}

bool Hero::CanAfford(Coins price) const
{
    return m_coins >= price;
}

bool Hero::SpendCoins(Coins price)
{
    if (!CanAfford(price))
    {
        return false;
    }
    m_coins = Coins{ GetCoins() - price.GetAmount() };
    return true;
}

int Hero::GetCoins() const
{
    return m_coins.GetAmount();
}

Inventory& Hero::GetInventory()
{
    return m_inventory;
}

const Inventory& Hero::GetInventory() const
{
    return m_inventory;
}

std::string_view Hero::GetRole() const
{
    return "Герой";
}

std::string Hero::Describe() const
{
    return "Герой: " + GetBaseInfo() + ", монеты: " + std::to_string(GetCoins());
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
