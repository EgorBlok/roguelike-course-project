#pragma once

#include "BaseCharacter.hpp"
#include "Enemy.hpp"
#include "Inventory.hpp"
#include "Coins.hpp"

class Hero final : public BaseCharacter
{
private:
    Coins m_coins{};
    Inventory m_inventory{};
    std::weak_ptr<Enemy> m_enemy{};

public:
    Hero(std::string_view name, int maxHealth, int attack);
    Hero(const Hero& other) = default;
    ~Hero() noexcept override = default;
    Hero& operator=(const Hero& other);
    Hero(Hero&& other) = delete;
    Hero& operator=(Hero&& other) = delete;

    void Heal(int amount);
    void AttackEnemy();
    void AttackEnemy(int roll);
    void SetEnemy(const std::shared_ptr<Enemy>& enemy);
    void AddCoins(int amount);

    int GetCoins() const;
    Inventory& GetInventory();
    const Inventory& GetInventory() const;
    std::string_view GetRole() const override;
    std::string Describe() const override;
    std::unique_ptr<BaseCharacter> Clone() const override;
    void ShowInfo() const override;
};
