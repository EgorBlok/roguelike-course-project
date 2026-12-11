#include "RoomEvent.hpp"

namespace
{
    template <typename... Handlers>
    struct Overloaded : Handlers...
    {
        using Handlers::operator()...;
    };
}

std::string DescribeEvent(const RoomEvent& event)
{
    return std::visit(Overloaded{
        [](const BattleEvent& battle)
        {
            return "Бой: " + battle.enemyName;
        },
        [](const LootEvent& loot)
        {
            return "Находка: " + loot.itemName;
        },
        [](const ShopEvent& shop)
        {
            return "Магазин: предложений " + std::to_string(shop.itemCount);
        }
    }, event);
}
