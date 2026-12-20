#pragma once

#include "Item.hpp"

#include <memory>

class Hero;

class Consumable : public Item
{
public:
    virtual bool Apply(Hero& hero, bool inBattle) const = 0;
    virtual std::unique_ptr<Consumable> Clone() const = 0;
};
