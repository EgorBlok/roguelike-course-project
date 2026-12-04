#include "Battle.hpp"
#include "BerserkerTalisman.hpp"
#include "Boss.hpp"
#include "GameRuleException.hpp"
#include "HealerTalisman.hpp"

#include <exception>
#include <iostream>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#endif

// Пункт 2: одна функция для разных реализаций интерфейса.
void ShowReward(const IRewardable& character)
{
    std::cout << "Награда: " << character.GetReward() << " монет\n";
}

// Пункт 5: проверяем наличие возможности, а не конкретный класс.
void CheckReward(const BaseCharacter& character)
{
    std::cout << character.GetName() << ": ";
    if (const auto* rewardable = dynamic_cast<const IRewardable*>(&character))
    {
        ShowReward(*rewardable);
    }
    else
    {
        std::cout << "Награда не предусмотрена\n";
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Hero hero{ "Рыцарь", 100, 20 };
    Enemy enemy{ "Орк", 30, 8 };
    Boss boss{ "Страж подземелья", 60, 12 };

    std::cout << "\n1. Интерфейс и множественное наследование\n";
    ShowReward(enemy);
    ShowReward(boss);

    std::cout << "\n2. Раннее и позднее связывание\n";
    const BaseCharacter& character = boss;
    std::cout << "GetKind через Boss: " << boss.GetKind() << '\n';
    std::cout << "GetKind через BaseCharacter: " << character.GetKind() << '\n';
    std::cout << "GetRole через BaseCharacter: " << character.GetRole() << '\n';

    std::cout << "\n3. Проверка типа\n";
    CheckReward(hero);
    CheckReward(enemy);
    CheckReward(boss);

    std::cout << "\n4. Динамическое конфигурирование\n";
    hero.GetInventory().EquipTalisman(std::make_unique<BerserkerTalisman>());
    std::cout << "Талисман: " << hero.GetInventory().GetTalisman() << '\n';
    std::cout << "Урон при проверке шанса 10: "
              << hero.GetInventory().GetActiveTalisman()->ModifyDamage(hero.GetAttack(), 10)
              << '\n';
    hero.GetInventory().EquipTalisman(std::make_unique<HealerTalisman>());
    std::cout << "Талисман: " << hero.GetInventory().GetTalisman() << '\n';
    std::cout << "Урон при проверке шанса 10: "
              << hero.GetInventory().GetActiveTalisman()->ModifyDamage(hero.GetAttack(), 10)
              << '\n';

    std::cout << "\n5. Глубокое копирование талисмана\n";
    Hero copy{ hero };
    copy.GetInventory().EquipTalisman(std::make_unique<BerserkerTalisman>());
    std::cout << "Оригинал: " << hero.GetInventory().GetTalisman() << '\n';
    std::cout << "Копия: " << copy.GetInventory().GetTalisman() << '\n';

    std::cout << "\n6. Исключения и строгая гарантия\n";
    try
    {
        for (int i = 0; i < 5; ++i)
        {
            hero.GetInventory().AddItem("Зелье");
        }
        std::cout << "Добавлено: " << hero.GetInventory().GetItemsCount() << '\n';
        hero.GetInventory().AddItem("Шестой предмет");
    }
    catch (const GameRuleException& error)
    {
        std::cout << "Отказ: " << error.what() << '\n';
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка инвентаря: " << error.what() << '\n';
        return 1;
    }
    std::cout << "Предметов после отказа: " << hero.GetInventory().GetItemsCount() << '\n';
    hero.GetInventory().RemoveItem("Зелье");
    std::cout << "После удаления: " << hero.GetInventory().GetItemsCount() << '\n';

    std::cout << "\n7. Пошаговый бой с обычным врагом и боссом\n";
    hero.TakeDamage(40);
    Battle first{ hero, std::make_shared<Enemy>("Скелет", 30, 8) };
    while (!first.IsFinished())
    {
        first.PlayRound();
    }
    if (hero.IsAlive())
    {
        Battle finalBattle{ hero, std::make_shared<Boss>("Страж", 60, 12) };
        while (!finalBattle.IsFinished())
        {
            finalBattle.PlayRound();
        }
    }
    std::cout << "Итог: " << (hero.IsAlive() ? "Победа" : "Поражение")
              << ", HP: " << hero.GetHealth() << ", монеты: " << hero.GetCoins() << '\n';

    std::cout << "\n8. Повторное действие после окончания боя\n";
    try
    {
        first.PlayRound();
    }
    catch (const GameRuleException& error)
    {
        std::cout << "Отказ: " << error.what() << '\n';
    }
    std::cout << "Монеты не изменились: " << hero.GetCoins() << '\n';

    return 0;
}
