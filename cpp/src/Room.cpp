#include "Room.hpp"
#include "Boss.hpp"
#include "GameRuleException.hpp"

#include <utility>

Room::Room(RoomEvent event)
    : m_event{ std::move(event) }
{
    if (IsCombat() && !GetEnemy())
    {
        throw GameRuleException{ "В боевой комнате нужен противник" };
    }
    if (std::holds_alternative<Loot>(m_event) && !GetLoot())
    {
        throw GameRuleException{ "В комнате с находкой нужен предмет" };
    }
}

bool Room::IsCombat() const
{
    return std::holds_alternative<std::unique_ptr<Enemy>>(m_event);
}

bool Room::IsBoss() const
{
    return dynamic_cast<const Boss*>(GetEnemy()) != nullptr;
}

bool Room::CanLeave() const
{
    const auto* enemy = GetEnemy();
    return !enemy || !enemy->IsAlive();
}

const Enemy* Room::GetEnemy() const
{
    const auto* enemy = std::get_if<std::unique_ptr<Enemy>>(&m_event);
    return enemy ? enemy->get() : nullptr;
}

const Loot* Room::GetLoot() const
{
    const auto* loot = std::get_if<Loot>(&m_event);
    return loot && GetItem(*loot) ? loot : nullptr;
}

const Shop* Room::GetShop() const
{
    return std::get_if<Shop>(&m_event);
}

std::unique_ptr<Battle> Room::CreateBattle(Hero& hero)
{
    if (!hero.IsAlive() || CanLeave())
    {
        return nullptr;
    }
    auto& enemy = std::get<std::unique_ptr<Enemy>>(m_event);
    return std::make_unique<Battle>(hero, *enemy);
}

bool Room::PickUpItem(Hero& hero, bool replace)
{
    auto* loot = std::get_if<Loot>(&m_event);
    return loot && hero.IsAlive() && hero.GetInventory().AcceptItem(*loot, replace);
}

bool Room::BuyItem(int index, Hero& hero, bool replace)
{
    auto* shop = std::get_if<Shop>(&m_event);
    return shop && shop->Buy(index, hero, replace);
}
