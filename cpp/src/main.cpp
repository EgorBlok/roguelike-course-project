#include "AgilityTalisman.hpp"
#include "AttackPotion.hpp"
#include "Battle.hpp"
#include "BerserkerTalisman.hpp"
#include "Boss.hpp"
#include "GameRuleException.hpp"
#include "HealerTalisman.hpp"
#include "HealingPotion.hpp"

#include <array>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>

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

    // Временное снаряжение для проверки предметов до появления комнат.
    void PrepareInventory(Inventory& inventory)
    {
        inventory.AddItem(std::make_unique<HealingPotion>());
        inventory.AddItem(std::make_unique<HealingPotion>());
        inventory.AddItem(std::make_unique<AttackPotion>());
        inventory.EquipTalisman(std::make_unique<HealerTalisman>());

        std::cout << "\nСтартовое снаряжение\n";
        inventory.ShowInfo();

        std::unique_ptr<ITalisman> berserker = std::make_unique<BerserkerTalisman>();
        std::unique_ptr<ITalisman> agility = std::make_unique<AgilityTalisman>();
        std::cout << "\nВыберите талисман на замену\n[1] " << *berserker << "\n[2] " << *agility
                  << "\n[0] Оставить текущий талисман\n";

        const int choice = ReadChoice(2);
        if (choice == 0)
        {
            return;
        }

        auto& selected = choice == 1 ? berserker : agility;
        std::cout << "Заменить «" << inventory.GetActiveTalisman()->GetName()
                  << "» на «" << selected->GetName() << "»? [1] Да  [0] Нет\n";
        if (ReadChoice(1) == 1)
        {
            inventory.EquipTalisman(std::move(selected), true);
        }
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

    void PlayBattle(Hero& hero, Enemy& enemy)
    {
        Battle battle{ hero, enemy };
        if (const auto* talisman = hero.GetInventory().GetActiveTalisman())
        {
            std::cout << "\nТалисман: " << *talisman << '\n';
        }
        int turn = 1;
        while (battle.IsActive())
        {
            std::cout << "\n--------------- Ход " << turn << " ---------------\n"
                      << hero << '\n' << enemy << "\n\n"
                      << "[1] Атаковать   [2] Инвентарь и зелья   [0] Выход\n";

            const int choice = ReadChoice(2);
            if (choice == 0)
            {
                return;
            }
            if (choice == 1)
            {
                battle.PerformTurn();
            }
            else if (!ChoosePotion(battle, hero.GetInventory()))
            {
                continue;
            }
            ++turn;
        }
        std::cout << "\nИтоги боя\n" << hero << '\n' << enemy << '\n';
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
        // До появления комнат игрок сам выбирает противника для одного боя.
        Hero hero{ "Рыцарь", 100, 15 };
        Enemy goblin{ "Гоблин", 35, 7 };
        Enemy skeleton{ "Скелет", 50, 10, EnemyAbility{ AbilityType::eDodge, 20 } };
        Boss dragon{ "Дракон", 100, 14 };
        const std::array<Enemy*, 3> enemies{ &goblin, &skeleton, &dragon };

        std::cout << "========== ПОДЗЕМЕЛЬЕ ==========\n"
                  << hero << "\n\nВыберите противника\n";
        for (std::size_t i = 0; i < enemies.size(); ++i)
        {
            std::cout << '[' << i + 1 << "] " << *enemies[i] << '\n';
        }
        std::cout << "[0] Выход\n";

        const int choice = ReadChoice(static_cast<int>(enemies.size()));
        if (choice != 0)
        {
            PrepareInventory(hero.GetInventory());
            PlayBattle(hero, *enemies[choice - 1]);
        }
    }
    catch (const GameRuleException& error)
    {
        std::cerr << "Ошибка игры: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
