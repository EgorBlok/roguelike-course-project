#pragma once

#include "BaseCharacter.hpp"
#include "IRewardable.hpp"

class Enemy : public BaseCharacter, public IRewardable
{
public:
    Enemy();
    Enemy(std::string_view name, int maxHealth, int attack);
    Enemy(const Enemy& other) = default;
    Enemy(Enemy&& other) noexcept = default;
    ~Enemy() noexcept override = default;
    Enemy& operator=(const Enemy& other) = default;
    Enemy& operator=(Enemy&& other) noexcept = default;

    int Attack() const;
    Enemy ShallowCopy() const;
    int GetReward() const override;
    std::string_view GetKind() const;
    std::string_view GetRole() const override;
    std::string Describe() const override;
    std::unique_ptr<BaseCharacter> Clone() const override;
    void ShowInfo() const override;
};
