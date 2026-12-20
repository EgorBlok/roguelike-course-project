#pragma once

#include "BaseCharacter.hpp"
#include "EnemyAbility.hpp"
#include "IRewardable.hpp"

class Enemy : public BaseCharacter, public IRewardable
{
private:
    EnemyAbility m_ability{};

public:
    Enemy(std::string_view name, int maxHealth, int attack, EnemyAbility ability = {});

    int CalculateAttack(int roll) const override;
    bool TryDodge(int roll) const override;
    int GetReward() const override;

    std::string_view GetRole() const override;
    std::string Describe() const override;
    std::unique_ptr<BaseCharacter> Clone() const override;
    void ShowInfo() const override;
};
