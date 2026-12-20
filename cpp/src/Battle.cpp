#include "Battle.hpp"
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

void Battle::Strike(const BaseCharacter& attacker, BaseCharacter& target)
{
    if (target.TryDodge(RollPercent()))
    {
        std::cout << target.GetName() << " уклоняется от атаки!\n";
        return;
    }

    const int damage = attacker.CalculateAttack(RollPercent());
    target.TakeDamage(damage);
    std::cout << attacker.GetName() << " наносит " << damage << " урона.";
    if (damage > attacker.GetAttack())
    {
        std::cout << " Критический удар!";
    }
    std::cout << '\n';
}

void Battle::CompleteVictory()
{
    m_state = BattleState::eVictory;
    const int reward = m_enemy.GetReward();
    m_hero.AddCoins(reward);
    std::cout << "Победа! Награда: " << reward << " монет.\n";

    const int oldHealth = m_hero.GetHealth();
    m_hero.OnVictory();
    if (m_hero.GetHealth() > oldHealth)
    {
        std::cout << "Талисман восстановил " << m_hero.GetHealth() - oldHealth << " HP.\n";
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

    Strike(m_enemy, m_hero);
    if (!m_hero.IsAlive())
    {
        m_state = BattleState::eDefeat;
        std::cout << "Поражение! Герой погиб.\n";
    }
    return m_state;
}

bool Battle::IsActive() const
{
    return m_state == BattleState::eActive;
}
