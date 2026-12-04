#pragma once

#include <memory>
#include <string_view>

class Hero;

class ITalisman
{
public:
    virtual ~ITalisman() noexcept = default;
    virtual std::string_view GetName() const = 0;
    virtual int ModifyDamage(int damage, int roll) const = 0;
    virtual void OnVictory(Hero& hero) const = 0;
    virtual std::unique_ptr<ITalisman> Clone() const = 0;
};
