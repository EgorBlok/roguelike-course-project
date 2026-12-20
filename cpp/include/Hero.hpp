#pragma once

#include "BaseCharacter.hpp"
#include "Coins.hpp"
#include "Inventory.hpp"

class Hero final : public BaseCharacter
{
private:
    Coins m_coins{};
    Inventory m_inventory{};

public:
    Hero(std::string_view name, int maxHealth, int attack);

    int CalculateAttack(int roll) const override;
    void Heal(int amount);
    void OnVictory();
    void AddCoins(int amount);

    int GetCoins() const;
    Inventory& GetInventory();
    const Inventory& GetInventory() const;
    std::string_view GetRole() const override;
    std::string Describe() const override;
    std::unique_ptr<BaseCharacter> Clone() const override;
    void ShowInfo() const override;
};
