#pragma once

#include "Battle.hpp"
#include "RoomEvent.hpp"

class Room
{
private:
    RoomEvent m_event;

public:
    explicit Room(RoomEvent event);

    bool IsCombat() const;
    bool IsBoss() const;
    bool CanLeave() const;

    const Enemy* GetEnemy() const;
    const Loot* GetLoot() const;
    const Shop* GetShop() const;

    std::unique_ptr<Battle> CreateBattle(Hero& hero);
    bool PickUpItem(Hero& hero, bool replace = false);
    bool BuyItem(int index, Hero& hero, bool replace = false);
};
