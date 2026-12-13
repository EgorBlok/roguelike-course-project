# Лабораторная работа №7 - Java: контейнеры, алгоритмы и лямбда-функции

Продолжение ЛР6. Проект - пошаговая игра о прохождении подземелья. Требуется JDK 21.

## Коллекции

| C++ | Java | Применение |
| --- | --- | --- |
| `std::array` | `Integer[]` | Три базовые цены |
| `std::vector` | `ArrayList` | Каталог персонажей, инвентарь, архив атак |
| `std::list` | `LinkedList` | Доступные предложения магазина, снятие отдельного предложения |
| `std::map` | `TreeMap` | Цены по названию товара, обход по ключу |
| `std::span` | `List.subList` | Вывод первых двух атак без копирования списка |

Каталог `CharacterCatalog<BaseCharacter>` хранит ссылки на Hero, Enemy и Boss. Методы `describe` и `getRole` вызываются полиморфно. `ArrayList` обеспечивает быстрый доступ по индексу и амортизированное O(1) добавление в конец; `LinkedList` позволяет удалять найденный узел без сдвига элементов (поиск O(n)); `TreeMap` обеспечивает O(log n) поиск по ключу. `subList` - представление части списка, а не независимая копия. Не изменяем исходный список структурно во время использования представления или потока.

## Алгоритмы

| C++ | Java | Применение |
| --- | --- | --- |
| min_element, max_element | Collections.min, Collections.max | Минимальная и максимальная атака |
| find | contains | Наличие атаки 20 |
| find_if | filter + findFirst | Поиск по имени и ID |
| copy | new ArrayList<>(source) | Архив атак |
| copy_if | filter + toList | Атаки больше 10 |
| erase | remove(Integer.valueOf(6)) | Удаление первой атаки 6 (в примере она одна) |
| erase_if | removeIf | Удаление побеждённых |
| sort | List.sort | Сортировка по атаке |
| transform | map + toList | Список атак |
| views::filter | filter | Живые персонажи |
| views::transform | map | Имена живых персонажей |
| any_of | anyMatch | Проверка порога атаки и доступности товаров |

`Stream.toList()` возвращает немодифицируемый список. Для изменяемого архива создаётся `ArrayList`. `filter` и `map` ленивы до терминальной операции. Поток используется один раз.

## Остальные требования

- `RoomEvent` - закрытый интерфейс, три вложенных `record` и исчерпывающий `switch` (Java 21). Комнаты содержат описания боя, находки либо магазина, не игровой цикл.
- `Shop` хранит `Function<Coins, Coins>`: обычная цена либо скидка 50% с округлением вниз. По сравнению с объектом поведения `Talisman` из ЛР5 лямбда компактнее для одной операции, но интерфейс удобнее для нескольких связанных методов.
- Лямбда `anyMatch` в `Shop` обращается к `this.getPrice`. Локальные переменные в Java должны быть final или effectively final. В Main показан закомментированный пример недопустимого присваивания и два разных порога.
- Аналог обобщённой лямбды - метод `<T> printAll(Collection<T>)`, который выводит числа и строки.
- Инвентарь теперь использует `ArrayList` и сохраняет ограничение в 5 предметов; `remove` удаляет лишь один экземпляр.

## Сборка и запуск (PowerShell)

Из каталога `java`:

```powershell
New-Item -ItemType Directory -Force build
$sources = Get-ChildItem -Path src -Filter *.java | ForEach-Object { $_.FullName }
javac --release 21 -encoding UTF-8 -Xlint:all -d build $sources
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
java '-Dstdout.encoding=UTF-8' -cp build Main
java '-Dstdout.encoding=UTF-8' -cp build Main | Out-File -Encoding utf8 output.txt
```