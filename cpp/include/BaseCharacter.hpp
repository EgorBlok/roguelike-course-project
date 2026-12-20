#pragma once

#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>

class BaseCharacter
{
private:
    std::string m_name{};
    int m_maxHealth{};
    int m_health{};
    int m_attack{};

protected:
    void RestoreHealth(int amount);

public:
    BaseCharacter(std::string_view name, int maxHealth, int attack);
    virtual ~BaseCharacter() = default;

    void TakeDamage(int damage);
    bool IsAlive() const;

    // roll - случайное число от 1 до 100 для проверки способности.
    virtual int CalculateAttack(int roll) const = 0;
    virtual bool TryDodge(int roll) const;

    std::string_view GetName() const;
    int GetHealth() const;
    int GetMaxHealth() const;
    virtual int GetAttack() const;

    virtual std::string_view GetRole() const = 0;
    virtual std::string Describe() const = 0;
    virtual std::unique_ptr<BaseCharacter> Clone() const = 0;
};

std::ostream& operator<<(std::ostream& out, const BaseCharacter& character);
