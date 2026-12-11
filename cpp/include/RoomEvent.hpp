#pragma once

#include <cstddef>
#include <string>
#include <variant>

struct BattleEvent
{
    std::string enemyName{};
};

struct LootEvent
{
    std::string itemName{};
};

struct ShopEvent
{
    std::size_t itemCount{};
};

using RoomEvent = std::variant<BattleEvent, LootEvent, ShopEvent>;

std::string DescribeEvent(const RoomEvent& event);
