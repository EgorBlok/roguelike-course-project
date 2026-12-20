#include "AttackPotion.hpp"
#include "Boss.hpp"
#include "GameRuleException.hpp"
#include "HealingPotion.hpp"
#include "Room.hpp"

#include <array>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{
    int ReadChoice(int maxChoice)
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

    bool ChoosePotion(Battle& battle, const Inventory& inventory)
    {
        inventory.ShowInfo();
        if (inventory.GetItemsCount() == 0)
        {
            std::cout << "Зелья закончились.\n";
            return false;
        }
        std::cout << "Выберите зелье. Его применение занимает ход.\n[0] Назад\n";
        const int choice = ReadChoice(inventory.GetItemsCount());
        if (choice == 0)
        {
            return false;
        }
        if (!battle.UseItem(choice - 1))
        {
            std::cout << "Здоровье уже полное. Зелье и ход сохранены.\n";
            return false;
        }
        return true;
    }

    void PlayBattle(Hero& hero, Room& room)
    {
        auto battle = room.CreateBattle(hero);
        if (!battle)
        {
            std::cout << "Комната уже пройдена.\n";
            return;
        }
        const Enemy& enemy = *room.GetEnemy();
        if (const auto* talisman = hero.GetInventory().GetActiveTalisman())
        {
            std::cout << "\nТалисман: " << *talisman << '\n';
        }
        int turn = 1;
        while (battle->IsActive())
        {
            std::cout << "\n--------------- Ход " << turn << " ---------------\n"
                      << hero << '\n' << enemy << "\n\n"
                      << "[1] Атаковать   [2] Инвентарь и зелья   [0] Завершить игру\n";

            const int choice = ReadChoice(2);
            if (choice == 0)
            {
                return;
            }
            if (choice == 1)
            {
                battle->PerformTurn();
            }
            else if (!ChoosePotion(*battle, hero.GetInventory()))
            {
                continue;
            }
            ++turn;
        }
        std::cout << "\nИтоги боя\n" << hero << '\n' << enemy << '\n';
    }

    bool ConfirmItem(const Inventory& inventory, const Loot& loot, bool& replace)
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

    void VisitLootRoom(Hero& hero, Room& room)
    {
        const auto* loot = room.GetLoot();
        if (!loot)
        {
            std::cout << "Здесь больше нет предметов.\n";
            return;
        }
        std::cout << "\nНаходка: " << *GetItem(*loot) << "\n[1] Подобрать   [0] Оставить\n";
        if (ReadChoice(1) == 0)
        {
            return;
        }

        bool replace{};
        if (ConfirmItem(hero.GetInventory(), *loot, replace) && room.PickUpItem(hero, replace))
        {
            std::cout << "Предмет получен.\n";
            hero.GetInventory().ShowInfo();
        }
    }

    void VisitShop(Hero& hero, Room& room)
    {
        const auto& offers = room.GetShop()->GetOffers();
        while (!offers.empty())
        {
            std::cout << "\n========== МАГАЗИН ==========\nМонеты: " << hero.GetCoins() << '\n';
            for (std::size_t i = 0; i < offers.size(); ++i)
            {
                std::cout << '[' << i + 1 << "] " << offers[i].GetPrice()
                          << " | " << *GetItem(offers[i].GetLoot()) << '\n';
            }
            std::cout << "[0] Покинуть магазин\n";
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
            if (room.BuyItem(choice - 1, hero, replace))
            {
                std::cout << "Покупка совершена. Осталось монет: " << hero.GetCoins() << '\n';
            }
        }
        std::cout << "Все товары распроданы.\n";
    }

    // До появления GameRun комнаты можно проверять в любом порядке.
    void ExploreRooms()
    {
        Hero hero{ "Рыцарь", 100, 15 };
        hero.AddCoins(20);
        hero.GetInventory().AddItem(std::make_unique<HealingPotion>());
        hero.GetInventory().AddItem(std::make_unique<AttackPotion>());

        std::array<Room, 5> rooms{
            Room{ std::make_unique<Enemy>("Гоблин", 35, 7) },
            Room{ std::make_unique<Enemy>("Скелет", 50, 10, EnemyAbility{ AbilityType::eDodge, 20 }) },
            Room{ std::make_unique<Boss>("Дракон", 100, 14) },
            Room{ CreateRandomLoot() },
            Room{ CreateShop() }
        };

        while (hero.IsAlive())
        {
            std::cout << "\n========== ПОДЗЕМЕЛЬЕ ==========\n" << hero << "\n\nВыберите комнату\n";
            for (std::size_t i = 0; i < rooms.size(); ++i)
            {
                const Room& room = rooms[i];
                std::cout << '[' << i + 1 << "] ";
                if (room.IsCombat())
                {
                    std::cout << *room.GetEnemy();
                    if (room.CanLeave())
                    {
                        std::cout << " (пройдена)";
                    }
                }
                else if (room.GetShop())
                {
                    std::cout << "Магазин";
                }
                else
                {
                    std::cout << (room.GetLoot() ? "Случайная находка" : "Пустая комната");
                }
                std::cout << '\n';
            }
            std::cout << "[6] Инвентарь   [0] Выход\n";
            const int choice = ReadChoice(6);
            if (choice == 0)
            {
                return;
            }
            if (choice == 6)
            {
                hero.GetInventory().ShowInfo();
                continue;
            }

            Room& room = rooms[choice - 1];
            if (room.IsCombat())
            {
                PlayBattle(hero, room);
                if (!room.CanLeave())
                {
                    return;
                }
            }
            else if (room.GetShop())
            {
                VisitShop(hero, room);
            }
            else
            {
                VisitLootRoom(hero, room);
            }
        }
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try
    {
        ExploreRooms();
    }
    catch (const GameRuleException& error)
    {
        std::cerr << "Ошибка игры: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
