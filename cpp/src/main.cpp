#include "Battle.hpp"
#include "Boss.hpp"
#include "GameRuleException.hpp"

#include <array>
#include <iostream>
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

    void PlayBattle(Hero& hero, Enemy& enemy)
    {
        Battle battle{ hero, enemy };
        int turn = 1;
        while (battle.IsActive())
        {
            std::cout << "\n--------------- Ход " << turn << " ---------------\n"
                      << hero << '\n' << enemy << "\n\n"
                      << "[1] Атаковать   [2] Инвентарь   [0] Выход\n";

            const int choice = ReadChoice(2);
            if (choice == 0)
            {
                return;
            }
            if (choice == 2)
            {
                hero.GetInventory().ShowInfo();
                continue;
            }

            battle.PerformTurn();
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
