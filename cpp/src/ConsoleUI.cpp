#include "ConsoleUI.hpp"
#include "ConsoleColor.hpp"
#include "NumericUtils.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

namespace
{
    constexpr auto LINE = "------------------------------------------------------------\n";

    void ShowTitle(std::string_view title)
    {
        std::cout << '\n' << Color::Cyan << LINE << "  " << title << '\n'
                  << LINE << Color::Reset;
    }

    void ShowHealth(const BaseCharacter& character)
    {
        constexpr int WIDTH = 20;
        const double percent = Percent(character.GetHealth(), character.GetMaxHealth());
        int filled = static_cast<int>(percent * WIDTH / 100);
        if (character.IsAlive() && filled == 0)
        {
            filled = 1;
        }

        auto color = Color::Green;
        if (percent <= 25)
        {
            color = Color::Red;
        }
        else if (percent <= 50)
        {
            color = Color::Yellow;
        }

        std::cout << '[' << color << std::string(filled, '#') << Color::Reset
                  << std::string(WIDTH - filled, '-') << "]  HP: " << character.GetHealth()
                  << '/' << character.GetMaxHealth() << "  |  Атака: " << character.GetAttack() << '\n';
    }

    void ShowHero(const Hero& hero)
    {
        std::cout << hero << "  |  " << Color::Yellow << "Монеты: " << hero.GetCoins()
                  << Color::Reset << '\n';
        ShowHealth(hero);
        if (const auto* talisman = hero.GetInventory().GetActiveTalisman())
        {
            std::cout << Color::Cyan << "Талисман: " << *talisman << Color::Reset << '\n';
        }
    }
}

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
        std::cout << Color::Red << "Введите число от 0 до " << maxChoice << '.' << Color::Reset << '\n';
    }
    return 0;
}

void ConsoleUI::ShowRules()
{
    ShowTitle("ПРАВИЛА ИГРЫ");
    std::cout << "Пройдите семь комнат и победите дракона. Вернуться назад нельзя.\n"
              << "В бою первым ходит герой. Выживший враг отвечает на атаку\n"
              << "или применение зелья. Просмотр инвентаря не тратит ход.\n\n"
              << "Зелье силы действует до конца боя. Лечиться можно и между боями.\n"
              << "В инвентаре есть место для пяти зелий и одного талисмана.\n"
              << "Талисман действует автоматически. При замене старый исчезает.\n\n"
              << "За победы вы получаете монеты. Магазин ждёт в четвёртой комнате.\n"
              << "Если герой погибнет, придётся начать заново.\n";
}

void ConsoleUI::ShowRoom(const GameRun& game, int turn)
{
    const Room& room = game.GetCurrentRoom();
    std::string title = "КОМНАТА " + std::to_string(game.GetRoomNumber()) + " / "
        + std::to_string(GameRun::ROOM_COUNT);
    if (game.InBattle())
    {
        title += room.IsBoss() ? "  |  БОСС" : "  |  БОЙ";
        title += "  |  Ход " + std::to_string(turn);
    }
    else if (room.GetShop())
    {
        title += "  |  МАГАЗИН";
    }
    else
    {
        title += room.GetLoot() ? "  |  НАХОДКА" : "  |  КОМНАТА ПРОЙДЕНА";
    }
    ShowTitle(title);
    ShowHero(game.GetHero());

    if (game.InBattle())
    {
        const Enemy& enemy = *room.GetEnemy();
        std::cout << '\n' << Color::Red << enemy << Color::Reset << '\n';
        ShowHealth(enemy);
        std::cout << LINE << "[1] Атаковать\n";
    }
    else if (const auto* loot = room.GetLoot())
    {
        std::cout << '\n' << Color::Cyan << "Находка: " << *GetItem(*loot)
                  << Color::Reset << '\n' << LINE << "[1] Подобрать\n";
    }
    else if (room.GetShop())
    {
        std::cout << LINE << "[1] Войти в магазин\n";
    }
    else
    {
        std::cout << LINE << "[1] Следующая комната\n";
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
    ShowTitle("ИНВЕНТАРЬ");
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
        std::cout << Color::Green << "Восстановлено " << game.GetHero().GetHealth() - health
                  << " HP." << Color::Reset << '\n';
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
        std::cout << Color::Red << "В инвентаре нет места для зелья." << Color::Reset << '\n';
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
        ShowTitle("МАГАЗИН");
        std::cout << Color::Yellow << "Монеты: " << hero.GetCoins() << Color::Reset << '\n';
        for (std::size_t i = 0; i < offers.size(); ++i)
        {
            std::cout << '[' << i + 1 << "] " << Color::Yellow << offers[i].GetPrice() << Color::Reset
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
            std::cout << Color::Red << "Недостаточно монет." << Color::Reset << '\n';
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
        std::cout << '\n' << Color::Green << LINE << "  ПОДЗЕМЕЛЬЕ ПРОЙДЕНО! Дракон побеждён.\n"
                  << LINE << Color::Reset;
    }
    else
    {
        std::cout << '\n' << Color::Red << LINE << "  ПОХОД ОКОНЧЕН. Герой погиб в комнате "
                  << game.GetRoomNumber() << ".\n" << LINE << Color::Reset;
    }
    ShowHero(game.GetHero());
    std::cout << "\n[1] Сыграть ещё раз   [0] В главное меню\n";
    return ReadChoice(1) == 1;
}

void ConsoleUI::Run()
{
    while (true)
    {
        ShowTitle("П О Д З Е М Е Л Ь Е");
        std::cout << "  [1] Начать игру\n  [2] Правила игры\n  [0] Выход\n" << LINE;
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
