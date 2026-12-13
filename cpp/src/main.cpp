#include "Hero.hpp"
#include "Enemy.hpp"
#include "Boss.hpp"
#include "CharacterCatalog.hpp"
#include "RoomEvent.hpp"
#include "Shop.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{
    void PrintNumbers(std::span<const int> values)
    {
        std::ranges::for_each(values, [](int value)
        {
            std::cout << value << ' ';
        });
        std::cout << '\n';
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    std::cout << std::boolalpha;

    // 1. vector и полиморфизм: замена массива указателей из ЛР 4.
    std::cout << "\n1. Контейнер персонажей\n";
    CharacterCatalog<BaseCharacter> characters;
    characters.Add(std::make_unique<Hero>("Рыцарь", 100, 20));
    characters.Add(std::make_unique<Enemy>("Орк", 30, 8));
    auto skeleton = std::make_unique<Enemy>("Скелет", 40, 6);
    skeleton->TakeDamage(40);
    characters.Add(std::move(skeleton));
    characters.Add(std::make_unique<Boss>("Дракон", 100, 25));

    std::ranges::for_each(characters.GetCharacters(), [](const auto& character)
    {
        std::cout << character->GetRole() << ": " << *character << '\n';
    });

    // 2. array, span, list, map и обобщённая лямбда.
    std::cout << "\n2. Цены и предложения магазина\n";
    const std::array<int, 3> basePrices{ 10, 15, 20 };
    Shop shop;
    shop.AddOffer("Зелье лечения", Coins{ basePrices[0] });
    shop.AddOffer("Зелье атаки", Coins{ basePrices[1] });
    shop.AddOffer("Берсерк", Coins{ basePrices[2] });
    shop.ShowPrices();

    const auto printAll = [](const auto& container)
    {
        std::ranges::for_each(container, [](const auto& element)
        {
            std::cout << element << "; ";
        });
        std::cout << '\n';
    };
    std::cout << "Цены (array): ";
    printAll(basePrices);
    std::cout << "Предложения (list): ";
    printAll(shop.GetOffers());
    shop.RemoveOffer("Зелье атаки");
    std::cout << "После снятия предложения: ";
    printAll(shop.GetOffers());

    // 3. min_element, max_element, find_if, sort.
    std::cout << "\n3. Поиск и сортировка\n";
    if (const auto* weakest = characters.FindWeakest())
    {
        std::cout << "Минимальная атака: " << weakest->GetName()
                  << " (" << weakest->GetAttack() << ")\n";
    }
    if (const auto* strongest = characters.FindStrongest())
    {
        std::cout << "Максимальная атака: " << strongest->GetName()
                  << " (" << strongest->GetAttack() << ")\n";
    }
    if (const auto* found = characters.Find("Орк"))
    {
        std::cout << "Найден: " << *found << '\n';
        std::cout << "По ID найден тот же объект: "
                  << (characters.Find(found->GetId()) == found) << '\n';
    }
    std::cout << "Гоблин не найден: " << (characters.Find("Гоблин") == nullptr) << '\n';
    characters.SortByAttack();
    std::ranges::for_each(characters.GetCharacters(), [](const auto& character)
    {
        std::cout << character->GetName() << ": " << character->GetAttack() << '\n';
    });

    // 4. transform, find, copy, copy_if, erase и span.
    std::cout << "\n4. Работа с характеристиками\n";
    const auto attacks = characters.GetAttacks();
    std::cout << "Атаки (vector): ";
    PrintNumbers(attacks);
    std::cout << "Базовые цены (array): ";
    PrintNumbers(basePrices);
    std::cout << "Первые две атаки (span): ";
    PrintNumbers(std::span{ attacks }.first(2));

    const auto foundAttack = std::ranges::find(attacks, 20);
    std::cout << "Атака 20 существует: " << (foundAttack != attacks.end()) << '\n';

    std::vector<int> archive;
    std::ranges::copy(attacks, std::back_inserter(archive));
    std::cout << "Копия атак: ";
    printAll(archive);

    std::vector<int> strongAttacks;
    std::ranges::copy_if(attacks, std::back_inserter(strongAttacks),
        [](int attack) { return attack > 10; });
    std::cout << "Атаки больше 10: ";
    printAll(strongAttacks);

    std::erase(archive, 6);
    std::cout << "Архив после удаления атаки 6: ";
    printAll(archive);

    // 5. Ленивые представления: создаются до изменения каталога.
    std::cout << "\n5. Представления и удаление\n";
    {
        auto livingNames = characters.GetCharacters()
            | std::views::filter([](const auto& character)
              {
                  return character->IsAlive();
              })
            | std::views::transform([](const auto& character)
              {
                  return character->GetName();
              });
        std::cout << "Живые персонажи: ";
        std::ranges::for_each(livingNames, [](std::string_view name)
        {
            std::cout << name << "; ";
        });
        std::cout << '\n';
    }
    std::cout << "Удалено побеждённых: " << characters.RemoveDefeated() << '\n';
    std::cout << "Осталось персонажей: " << characters.Size() << '\n';

    // 6. Захват по значению и ссылке. any_of.
    std::cout << "\n6. Захват переменных\n";
    int limit = 10;
    const auto byValue = [limit](int attack) { return attack > limit; };
    const auto byReference = [&limit](int attack) { return attack > limit; };
    limit = 30;
    std::cout << "Текущий порог: " << limit << '\n';
    std::cout << "Захват по значению (порог 10): "
              << std::ranges::any_of(attacks, byValue) << '\n';
    std::cout << "Захват по ссылке (порог 30): "
              << std::ranges::any_of(attacks, byReference) << '\n';

    // 7. Захват this и замена поведения через std::function.
    std::cout << "\n7. Правило цены магазина\n";
    const Coins budget{ 8 };
    std::cout << "Обычная цена зелья: " << shop.GetPrice("Зелье лечения") << '\n';
    std::cout << "Доступны товары за " << budget << ": "
              << shop.HasAffordableOffer(budget) << '\n';
    shop.SetPriceRule([](Coins price)
    {
        return Coins{ price.GetAmount() / 2 };
    });
    std::cout << "Цена со скидкой 50% (округление вниз): "
              << shop.GetPrice("Зелье лечения") << '\n';
    std::cout << "Доступны товары за " << budget << ": "
              << shop.HasAffordableOffer(budget) << '\n';

    // 8. variant и visit.
    std::cout << "\n8. События комнат\n";
    const std::vector<RoomEvent> rooms{
        BattleEvent{ "Орк" },
        LootEvent{ "Зелье лечения" },
        ShopEvent{ shop.GetOffers().size() },
        BattleEvent{ "Дракон" }
    };
    std::ranges::for_each(rooms, [](const RoomEvent& room)
    {
        std::cout << DescribeEvent(room) << '\n';
    });

    // 9. Инвентарь: удаление одного предмета через find + erase.
    std::cout << "\n9. Инвентарь\n";
    Inventory inventory;
    inventory.AddItem("Зелье лечения");
    inventory.AddItem("Зелье атаки");
    inventory.AddItem("Зелье лечения");
    inventory.RemoveItem("Зелье лечения");
    inventory.ShowInfo();

    return 0;
}
