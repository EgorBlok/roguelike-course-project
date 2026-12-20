#pragma once

#include "Room.hpp"

#include <array>
#include <memory>

enum class RunState
{
    eActive,
    eVictory,
    eDefeat
};

class GameRun
{
public:
    static constexpr int ROOM_COUNT = 7;

private:
    Hero m_hero{ "Рыцарь", 100, 15 };
    std::array<Room, ROOM_COUNT> m_rooms;
    int m_currentRoomIndex{ 0 };
    RunState m_state{ RunState::eActive };

    // Бой ссылается на героя и противника из текущей комнаты.
    std::unique_ptr<Battle> m_battle{};

    void StartBattle();
    void ProcessBattleResult();

public:
    GameRun();
    GameRun(const GameRun&) = delete;
    GameRun& operator=(const GameRun&) = delete;

    const Hero& GetHero() const;
    const Room& GetCurrentRoom() const;
    int GetRoomNumber() const;
    RunState GetState() const;
    bool IsActive() const;
    bool InBattle() const;
    bool CanAdvance() const;

    bool Advance();
    bool PerformTurn();
    bool UseItem(int index);
    bool PickUpItem(bool replace = false);
    bool BuyItem(int index, bool replace = false);
};
