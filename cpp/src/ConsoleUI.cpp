#include "ConsoleUI.hpp"

#include <iostream>
#include <sstream>
#include <string>

int ConsoleUI::ReadChoice(int maxChoice)
{
    std::string line;
    while (std::cout << "Ваш выбор: " && std::getline(std::cin, line))
    {
        std::istringstream input{ line };
        int choice{};
        char extra{};
        if (input >> choice && !(input >> extra) && choice >= 0 && choice <= maxChoice)
        {
            return choice;
        }
        std::cout << "Введите число от 0 до " << maxChoice << ".\n";
    }
    return 0;
}

void ConsoleUI::ShowRules()
{
    std::cout << "\n========== ПРАВИЛА ИГРЫ ==========\n"
              << "Пройдите семь комнат и победите дракона. Вернуться назад нельзя.\n"
              << "В бою вы ходите первым. После атаки или применения зелья враг отвечает.\n"
              << "Зелье силы действует до конца боя. Лечиться можно и между боями.\n"
              << "В инвентаре есть место для пяти зелий и одного талисмана.\n"
              << "Талисман срабатывает автоматически. При замене старый талисман исчезает.\n"
              << "За победы вы получаете монеты. Магазин находится в четвёртой комнате.\n"
              << "При гибели героя прохождение заканчивается.\n";
}

void ConsoleUI::ShowRoom(const GameRun& game, int turn)
{
    const Room& room = game.GetCurrentRoom();
    std::cout << "\n========== КОМНАТА " << game.GetRoomNumber() << " / " << GameRun::ROOM_COUNT;
    if (game.InBattle())
    {
        std::cout << (room.IsBoss() ? " | БОСС" : " | БОЙ") << " | Ход " << turn;
    }
    std::cout << " ==========\n" << game.GetHero() << '\n';
    if (const auto* talisman = game.GetHero().GetInventory().GetActiveTalisman())
    {
        std::cout << "Талисман: " << *talisman << '\n';
    }

    if (game.InBattle())
    {
        std::cout << *room.GetEnemy() << "\n\n[1] Атаковать\n";
    }
    else if (const auto* loot = room.GetLoot())
    {
        std::cout << "Находка: " << *GetItem(*loot) << "\n\n[1] Подобрать\n";
    }
    else if (room.GetShop())
    {
        std::cout << "\n[1] Войти в магазин\n";
    }
    else
    {
        std::cout << "\n[1] Следующая комната\n";
    }

    std::cout << "[2] Инвентарь и зелья\n";
    if (room.GetLoot() || room.GetShop())
    {
        std::cout << "[3] Следующая комната\n";
    }
    std::cout << "[0] Завершить поход и вернуться в меню\n";
}

bool ConsoleUI::OpenInventory(GameRun& game)
{
    const auto& inventory = game.GetHero().GetInventory();
    inventory.ShowInfo();
    if (inventory.GetItemsCount() == 0)
    {
        std::cout << "Зелья закончились.\n";
        return false;
    }

    if (game.InBattle())
    {
        std::cout << "Применение зелья занимает ход.\n";
    }
    else
    {
        std::cout << "Вне боя можно использовать только зелье лечения.\n";
    }
    std::cout << "Выберите зелье или [0] Назад\n";
    const int choice = ReadChoice(inventory.GetItemsCount());
    if (choice == 0)
    {
        return false;
    }

    const int health = game.GetHero().GetHealth();
    const bool inBattle = game.InBattle();
    if (!game.UseItem(choice - 1))
    {
        std::cout << "Сейчас это зелье применить нельзя. Оно осталось в инвентаре.\n";
        return false;
    }
    if (!inBattle)
    {
        std::cout << "Восстановлено " << game.GetHero().GetHealth() - health << " HP.\n";
    }
    return true;
}

bool ConsoleUI::ConfirmItem(const Inventory& inventory, const Loot& loot, bool& replace)
{
    replace = false;
    if (inventory.CanAccept(loot))
    {
        return true;
    }
    if (!IsTalisman(loot))
    {
        std::cout << "В инвентаре нет места для зелья.\n";
        return false;
    }

    std::cout << "Заменить «" << inventory.GetActiveTalisman()->GetName()
              << "» на «" << GetItem(loot)->GetName() << "»? [1] Да  [0] Нет\n";
    replace = ReadChoice(1) == 1;
    return replace;
}

void ConsoleUI::PickUpItem(GameRun& game)
{
    const Loot& loot = *game.GetCurrentRoom().GetLoot();
    bool replace{};
    if (ConfirmItem(game.GetHero().GetInventory(), loot, replace) && game.PickUpItem(replace))
    {
        std::cout << "Предмет получен.\n";
        game.GetHero().GetInventory().ShowInfo();
    }
}

void ConsoleUI::VisitShop(GameRun& game)
{
    const Hero& hero = game.GetHero();
    const auto& offers = game.GetCurrentRoom().GetShop()->GetOffers();
    while (!offers.empty())
    {
        std::cout << "\n========== МАГАЗИН ==========\nМонеты: " << hero.GetCoins() << '\n';
        for (std::size_t i = 0; i < offers.size(); ++i)
        {
            std::cout << '[' << i + 1 << "] " << offers[i].GetPrice()
                      << " | " << *GetItem(offers[i].GetLoot()) << '\n';
        }
        std::cout << "[0] Назад в комнату\n";
        const int choice = ReadChoice(static_cast<int>(offers.size()));
        if (choice == 0)
        {
            return;
        }

        const auto& offer = offers[choice - 1];
        if (!hero.CanAfford(offer.GetPrice()))
        {
            std::cout << "Недостаточно монет.\n";
            continue;
        }

        bool replace{};
        if (!ConfirmItem(hero.GetInventory(), offer.GetLoot(), replace))
        {
            continue;
        }
        if (game.BuyItem(choice - 1, replace))
        {
            std::cout << "Покупка совершена. Осталось монет: " << hero.GetCoins() << '\n';
        }
    }
    std::cout << "Все товары распроданы.\n";
}

bool ConsoleUI::PlayRun()
{
    GameRun game;
    int turn = 1;
    while (game.IsActive())
    {
        const Room& room = game.GetCurrentRoom();
        ShowRoom(game, turn);
        const int choice = ReadChoice(room.GetLoot() || room.GetShop() ? 3 : 2);
        if (choice == 0)
        {
            return false;
        }
        if (choice == 2)
        {
            if (OpenInventory(game) && game.InBattle())
            {
                ++turn;
            }
        }
        else if (game.InBattle())
        {
            game.PerformTurn();
            ++turn;
        }
        else if (choice == 1 && room.GetLoot())
        {
            PickUpItem(game);
        }
        else if (choice == 1 && room.GetShop())
        {
            VisitShop(game);
        }
        else if (game.Advance())
        {
            turn = 1;
        }
    }

    if (game.GetState() == RunState::eVictory)
    {
        std::cout << "\nПОДЗЕМЕЛЬЕ ПРОЙДЕНО! Дракон побеждён.\n";
    }
    else
    {
        std::cout << "\nПОХОД ОКОНЧЕН. Герой погиб в комнате " << game.GetRoomNumber() << ".\n";
    }
    std::cout << game.GetHero() << "\n\n[1] Сыграть ещё раз   [0] В главное меню\n";
    return ReadChoice(1) == 1;
}

void ConsoleUI::Run()
{
    while (true)
    {
        std::cout << "\n========== ПОДЗЕМЕЛЬЕ ==========\n"
                  << "[1] Начать игру\n[2] Правила игры\n[0] Выход\n";
        const int choice = ReadChoice(2);
        if (choice == 0)
        {
            return;
        }
        if (choice == 2)
        {
            ShowRules();
            continue;
        }

        bool playAgain = true;
        while (playAgain)
        {
            playAgain = PlayRun();
        }
    }
}
