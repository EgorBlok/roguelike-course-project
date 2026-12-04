#pragma once

#include "Enemy.hpp"

class Boss final : public Enemy
{
public:
    Boss(std::string_view name, int maxHealth, int attack);
    ~Boss() noexcept override = default;
    int GetReward() const override;
    std::string_view GetRole() const override;
    std::string Describe() const override;
    std::unique_ptr<BaseCharacter> Clone() const override;
};
