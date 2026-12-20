#pragma once

#include "Item.hpp"

#include <memory>

class Hero;

class ITalisman : public Item
{
public:
    // Каждый талисман переопределяет только свой эффект.
    virtual int ModifyDamage(int damage, int) const { return damage; }
    virtual bool TryDodge(int) const { return false; }
    virtual void OnVictory(Hero&) const {}
    virtual std::unique_ptr<ITalisman> Clone() const = 0;
};
