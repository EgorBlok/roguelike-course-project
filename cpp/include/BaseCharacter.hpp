#pragma once

#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>

class BaseCharacter
{
private:
    inline static int s_createdCount{ 0 };
    int m_id{};
    std::string m_name{};
    int m_maxHealth{};
    int m_health{};
    int m_attack{};

protected:
    void RestoreHealth(int amount);
    std::string GetBaseInfo() const;

public:
    BaseCharacter(std::string_view name, int maxHealth, int attack);
    BaseCharacter(const BaseCharacter& other);
    BaseCharacter& operator=(const BaseCharacter& other);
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
    int GetId() const;
    static int GetCreatedCount();

    virtual std::string_view GetRole() const = 0;
    virtual std::string Describe() const = 0;
    virtual std::unique_ptr<BaseCharacter> Clone() const = 0;
    virtual void ShowInfo() const = 0;
};

std::ostream& operator<<(std::ostream& out, const BaseCharacter& character);
