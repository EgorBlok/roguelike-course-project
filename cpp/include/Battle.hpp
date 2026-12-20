#pragma once

#include "Enemy.hpp"
#include "Hero.hpp"

enum class BattleState
{
    eActive,
    eVictory,
    eDefeat
};

class Battle
{
private:
    Hero& m_hero;
    Enemy& m_enemy;
    BattleState m_state{ BattleState::eActive };

    void Strike(const BaseCharacter& attacker, BaseCharacter& target);
    void CompleteVictory();
    void EnemyTurn();

public:
    Battle(Hero& hero, Enemy& enemy);
    ~Battle();
    Battle(const Battle&) = delete;
    Battle& operator=(const Battle&) = delete;

    BattleState PerformTurn();
    bool UseItem(int index);
    bool IsActive() const;
};
