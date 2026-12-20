#include "Battle.hpp"
#include "ConsoleColor.hpp"
#include "GameRuleException.hpp"

#include <iostream>
#include <random>

namespace
{
    int RollPercent()
    {
        static std::mt19937 generator{ std::random_device{}() };
        std::uniform_int_distribution<int> distribution{ 1, 100 };
        return distribution(generator);
    }
}

Battle::Battle(Hero& hero, Enemy& enemy)
    : m_hero{ hero }
    , m_enemy{ enemy }
{
    if (!m_hero.IsAlive() || !m_enemy.IsAlive())
    {
        throw GameRuleException{ "Для начала боя нужны два живых участника" };
    }
}

Battle::~Battle()
{
    // Игрок может выйти до завершения боя.
    if (IsActive())
    {
        m_hero.ResetAttackBonus();
    }
}

void Battle::Strike(const BaseCharacter& attacker, BaseCharacter& target)
{
    if (target.TryDodge(RollPercent()))
    {
        std::cout << target.GetName() << " уклоняется от атаки!\n";
        return;
    }

    const int damage = attacker.CalculateAttack(RollPercent());
    target.TakeDamage(damage);
    std::cout << attacker.GetName() << " наносит " << Color::Red << damage << " урона." << Color::Reset;
    if (damage > attacker.GetAttack())
    {
        std::cout << Color::Red << " Критический удар!" << Color::Reset;
    }
    std::cout << '\n';
}

void Battle::CompleteVictory()
{
    m_state = BattleState::eVictory;
    m_hero.ResetAttackBonus();
    const int reward = m_enemy.GetReward();
    m_hero.AddCoins(reward);
    std::cout << Color::Green << "Победа! " << Color::Yellow
              << "Награда: " << reward << " монет." << Color::Reset << '\n';

    const int oldHealth = m_hero.GetHealth();
    m_hero.OnVictory();
    if (m_hero.GetHealth() > oldHealth)
    {
        std::cout << Color::Green << "Талисман восстановил " << m_hero.GetHealth() - oldHealth
                  << " HP." << Color::Reset << '\n';
    }
}

BattleState Battle::PerformTurn()
{
    if (!IsActive())
    {
        throw GameRuleException{ "Нельзя продолжить завершённый бой" };
    }

    Strike(m_hero, m_enemy);
    if (!m_enemy.IsAlive())
    {
        CompleteVictory();
        return m_state;
    }

    EnemyTurn();
    return m_state;
}

bool Battle::UseItem(int index)
{
    if (!IsActive())
    {
        return false;
    }

    const int oldHealth = m_hero.GetHealth();
    const int oldAttack = m_hero.GetAttack();
    if (!m_hero.UseItem(index, true))
    {
        return false;
    }

    if (m_hero.GetHealth() > oldHealth)
    {
        std::cout << Color::Green << "Восстановлено " << m_hero.GetHealth() - oldHealth
                  << " HP." << Color::Reset << '\n';
    }
    if (m_hero.GetAttack() > oldAttack)
    {
        std::cout << "Атака до конца боя: " << m_hero.GetAttack() << ".\n";
    }
    EnemyTurn();
    return true;
}

void Battle::EnemyTurn()
{
    Strike(m_enemy, m_hero);
    if (!m_hero.IsAlive())
    {
        m_state = BattleState::eDefeat;
        m_hero.ResetAttackBonus();
    }
}

bool Battle::IsActive() const
{
    return m_state == BattleState::eActive;
}
