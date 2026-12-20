#pragma once

#include "BaseCharacter.hpp"
#include "Coins.hpp"
#include "Inventory.hpp"

class Hero final : public BaseCharacter
{
private:
    Coins m_coins{};
    Inventory m_inventory{};
    int m_attackBonus{};

public:
    Hero(std::string_view name, int maxHealth, int attack);

    int GetAttack() const override;
    int CalculateAttack(int roll) const override;
    bool TryDodge(int roll) const override;
    void BoostAttack(int amount);
    void ResetAttackBonus();
    bool UseItem(int index, bool inBattle);
    void Heal(int amount);
    void OnVictory();
    void AddCoins(int amount);
    bool CanAfford(Coins price) const;
    bool SpendCoins(Coins price);

    int GetCoins() const;
    Inventory& GetInventory();
    const Inventory& GetInventory() const;
    std::string_view GetRole() const override;
    std::string Describe() const override;
    std::unique_ptr<BaseCharacter> Clone() const override;
    void ShowInfo() const override;
};
