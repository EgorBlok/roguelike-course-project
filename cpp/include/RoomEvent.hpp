#pragma once

#include "Enemy.hpp"
#include "Loot.hpp"
#include "Shop.hpp"

#include <memory>
#include <variant>

// В каждой комнате находится что-то одно.
using RoomEvent = std::variant<std::unique_ptr<Enemy>, Loot, Shop>;

Loot CreateRandomLoot();
Shop CreateShop();
