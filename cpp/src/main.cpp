#include "Hero.hpp"
#include "Enemy.hpp"
#include "Boss.hpp"
#include "Coins.hpp"
#include "CharacterCatalog.hpp"
#include "NumericUtils.hpp"

#include <iostream>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << std::boolalpha;

    Hero hero{ "Рыцарь", 100, 20 };
    Enemy enemy{ "Орк", 30, 8 };
    Boss boss{ "Страж", 60, 12 };

    // 1. Перегрузка методов.
    std::cout << "\n1. Перегрузка методов\n";

    CharacterCatalog<Enemy> enemies;

    auto orc = std::make_unique<Enemy>("Орк", 30, 8);
    const int orcId = orc->GetId();

    enemies.Add(std::move(orc));

    const auto* byName = enemies.Find("Орк");
    const auto* byId = enemies.Find(orcId);

    if (byName && byId)
    {
        std::cout << "По имени: " << *byName << '\n';
        std::cout << "По ID: " << *byId << '\n';
        std::cout << "Один объект: "
                  << (byName == byId) << '\n';
    }

    std::cout << "Несуществующий персонаж: "
              << (enemies.Find("Гоблин") == nullptr)
              << '\n';

    // 2. Перегрузка операторов.
    std::cout << "\n2. Перегрузка операторов\n";

    const Coins reward{ 10 };
    const Coins bonus{ 5 };

    Coins total = reward + bonus;

    std::cout << reward << " + " << bonus
              << " = " << total << '\n';

    total += Coins{ 20 };

    std::cout << "После += 20: " << total << '\n';

    std::cout << "reward == bonus: "
              << (reward == bonus) << '\n';

    std::cout << "reward == Coins(10): "
              << (reward == Coins{ 10 }) << '\n';

    std::cout << "reward > bonus: "
              << (reward > bonus) << '\n';

    std::cout << "reward < total: "
              << (reward < total) << '\n';

    hero.AddCoins(10);
    hero.AddCoins(5);

    std::cout << "Монеты героя: "
              << hero.GetCoins() << '\n';

    // 3. Дружественная функция и вывод иерархии.
    std::cout << "\n3. Вывод объектов\n";

    std::cout << "Дружественная функция: "
              << total << '\n';

    const BaseCharacter& heroRef = hero;
    const BaseCharacter& enemyRef = enemy;
    const BaseCharacter& bossRef = boss;

    std::cout << heroRef << '\n';
    std::cout << enemyRef << '\n';
    std::cout << bossRef << '\n';

    // 4. Шаблонная функция и концепт.
    std::cout << "\n4. Шаблонная функция\n";

    hero.TakeDamage(35);

    std::cout << "Здоровье героя: "
              << Percent(hero.GetHealth(),
                         hero.GetMaxHealth())
              << "%\n";

    std::cout << "Дробные числа: "
              << Percent(2.5, 10.0)
              << "%\n";

    // Недопустимый тип: концепт Numeric не выполнен.
    // Percent("65", "100");

    // 5. Шаблонный класс и шаблонный метод.
    std::cout << "\n5. Шаблонный класс\n";

    CharacterCatalog<Boss> bosses;

    bosses.Add(
        std::make_unique<Boss>("Страж", 60, 12));

    bosses.Add(
        std::make_unique<Boss>("Дракон", 100, 25));

    std::cout << "До переноса:\n";
    std::cout << "Противников: "
              << enemies.Size() << '\n';
    std::cout << "Боссов: "
              << bosses.Size() << '\n';

    enemies.TakeAll(bosses);

    std::cout << "После переноса:\n";
    std::cout << "Противников: "
              << enemies.Size() << '\n';
    std::cout << "Боссов: "
              << bosses.Size() << '\n';

    const auto* dragon = enemies.Find("Дракон");

    if (dragon)
    {
        std::cout << "Найден: " << *dragon << '\n';
    }

    // Недопустимые операции:
    // CharacterCatalog<int> numbers;
    // bosses.TakeAll(enemies);

    return 0;
}