#pragma once

#include "Hero.hpp"

class Battle
{
private:
    Hero& m_hero;
    std::shared_ptr<Enemy> m_enemy;
    bool m_finished{ false };

    void CompleteVictory();

public:
    Battle(Hero& hero, std::shared_ptr<Enemy> enemy);
    ~Battle() noexcept = default;
    Battle(const Battle&) = delete;
    Battle& operator=(const Battle&) = delete;

    void PlayRound();
    bool IsFinished() const;
};
