#include "GameRun.hpp"
#include "AttackPotion.hpp"
#include "Boss.hpp"
#include "HealingPotion.hpp"

#include <random>

namespace
{
    bool RandomChoice()
    {
        static std::mt19937 generator{ std::random_device{}() };
        std::bernoulli_distribution choice{ 0.5 };
        return choice(generator);
    }

    Room CreateFirstBattle()
    {
        if (RandomChoice())
        {
            return Room{ std::make_unique<Enemy>("Гоблин", 35, 5) };
        }
        return Room{ std::make_unique<Enemy>("Пещерная крыса", 30, 8) };
    }

    Room CreateSecondBattle()
    {
        if (RandomChoice())
        {
            return Room{ std::make_unique<Enemy>("Скелет", 40, 7, EnemyAbility{ AbilityType::eDodge, 15 }) };
        }
        return Room{ std::make_unique<Enemy>("Разбойник", 45, 7, EnemyAbility{ AbilityType::eCriticalHit, 20 }) };
    }

    Room CreateThirdBattle()
    {
        if (RandomChoice())
        {
            return Room{ std::make_unique<Enemy>("Орк", 55, 9, EnemyAbility{ AbilityType::eCriticalHit, 20 }) };
        }
        return Room{ std::make_unique<Enemy>("Тёмный рыцарь", 60, 9, EnemyAbility{ AbilityType::eDodge, 10 }) };
    }
}

GameRun::GameRun()
    : m_rooms{
        CreateFirstBattle(),
        Room{ CreateRandomLoot() },
        CreateSecondBattle(),
        Room{ CreateShop() },
        CreateThirdBattle(),
        Room{ CreateRandomLoot() },
        Room{ std::make_unique<Boss>("Дракон", 100, 11) }
    }
{
    m_hero.GetInventory().AddItem(std::make_unique<HealingPotion>());
    m_hero.GetInventory().AddItem(std::make_unique<AttackPotion>());
    StartBattle();
}

const Hero& GameRun::GetHero() const
{
    return m_hero;
}

const Room& GameRun::GetCurrentRoom() const
{
    return m_rooms[m_currentRoomIndex];
}

int GameRun::GetRoomNumber() const
{
    return m_currentRoomIndex + 1;
}

RunState GameRun::GetState() const
{
    return m_state;
}

bool GameRun::IsActive() const
{
    return m_state == RunState::eActive;
}

bool GameRun::InBattle() const
{
    return m_battle != nullptr;
}

bool GameRun::CanAdvance() const
{
    return IsActive() && GetCurrentRoom().CanLeave() && GetRoomNumber() < ROOM_COUNT;
}

bool GameRun::Advance()
{
    if (!CanAdvance())
    {
        return false;
    }
    ++m_currentRoomIndex;
    if (GetCurrentRoom().IsCombat())
    {
        StartBattle();
    }
    return true;
}

void GameRun::StartBattle()
{
    m_battle = m_rooms[m_currentRoomIndex].CreateBattle(m_hero);
}

void GameRun::ProcessBattleResult()
{
    if (m_battle->IsActive())
    {
        return;
    }

    m_battle.reset();
    if (!m_hero.IsAlive())
    {
        m_state = RunState::eDefeat;
    }
    else if (GetCurrentRoom().IsBoss())
    {
        m_state = RunState::eVictory;
    }
}

bool GameRun::PerformTurn()
{
    if (!InBattle())
    {
        return false;
    }
    m_battle->PerformTurn();
    ProcessBattleResult();
    return true;
}

bool GameRun::UseItem(int index)
{
    if (!IsActive())
    {
        return false;
    }
    if (!InBattle())
    {
        return m_hero.UseItem(index, false);
    }

    // После зелья противник отвечает и может победить героя.
    if (!m_battle->UseItem(index))
    {
        return false;
    }
    ProcessBattleResult();
    return true;
}

bool GameRun::PickUpItem(bool replace)
{
    return IsActive() && m_rooms[m_currentRoomIndex].PickUpItem(m_hero, replace);
}

bool GameRun::BuyItem(int index, bool replace)
{
    return IsActive() && m_rooms[m_currentRoomIndex].BuyItem(index, m_hero, replace);
}
