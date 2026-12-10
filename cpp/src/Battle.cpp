#include "Battle.hpp"
#include "GameRuleException.hpp"
#include "IRewardable.hpp"

#include <iostream>
#include <utility>

namespace
{
    void GiveReward(Hero& hero, const IRewardable& defeated)
    {
        const int reward = defeated.GetReward();
        hero.AddCoins(reward);
        std::cout << "Награда: " << reward << " монет\n";
    }
}

Battle::Battle(Hero& hero, std::shared_ptr<Enemy> enemy)
    : m_hero{ hero }
    , m_enemy{ std::move(enemy) }
{
    if (!m_hero.IsAlive() || !m_enemy || !m_enemy->IsAlive())
    {
        throw GameRuleException{ "Для начала боя нужны два живых участника" };
    }
}

void Battle::CompleteVictory()
{
    m_finished = true;
    std::cout << m_enemy->GetName() << " побеждён!\n";
    GiveReward(m_hero, *m_enemy);
    if (const auto* talisman = m_hero.GetInventory().GetActiveTalisman())
    {
        const int oldHealth = m_hero.GetHealth();
        talisman->OnVictory(m_hero);
        if (m_hero.GetHealth() > oldHealth)
        {
            std::cout << "Талисман восстановил " << m_hero.GetHealth() - oldHealth
                      << " HP\n";
        }
    }
}

void Battle::PlayRound()
{
    if (m_finished || !m_hero.IsAlive() || !m_enemy->IsAlive())
    {
        throw GameRuleException{ "Нельзя продолжить завершённый бой" };
    }
    m_hero.SetEnemy(m_enemy);
    m_hero.AttackEnemy();
    if (!m_enemy->IsAlive())
    {
        CompleteVictory();
        return;
    }

    const int damage = m_enemy->Attack();
    m_hero.TakeDamage(damage);
    std::cout << m_enemy->GetName() << " атакует: " << damage
              << " урона, HP героя: " << m_hero.GetHealth() << '\n';
    if (!m_hero.IsAlive())
    {
        m_finished = true;
        std::cout << "Герой побеждён. Поражение!\n";
    }
}

bool Battle::IsFinished() const { return m_finished; }
