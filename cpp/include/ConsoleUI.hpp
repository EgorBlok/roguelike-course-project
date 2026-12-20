#pragma once

#include "GameRun.hpp"

class ConsoleUI
{
private:
    int ReadChoice(int maxChoice);
    void ShowRules();
    void ShowRoom(const GameRun& game, int turn);
    bool OpenInventory(GameRun& game);
    bool ConfirmItem(const Inventory& inventory, const Loot& loot, bool& replace);
    void PickUpItem(GameRun& game);
    void VisitShop(GameRun& game);
    bool PlayRun();

public:
    void Run();
};
