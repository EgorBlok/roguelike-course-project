#include "ConsoleColor.hpp"
#include "ConsoleUI.hpp"
#include "GameRuleException.hpp"

#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    const auto oldCodePage = GetConsoleOutputCP();
    SetConsoleOutputCP(CP_UTF8);

    const auto output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD oldMode{};
    const bool useColor = GetConsoleMode(output, &oldMode)
        && SetConsoleMode(output, oldMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    if (useColor)
    {
        Color::Enable();
    }
#endif

    int result = 0;
    try
    {
        ConsoleUI ui;
        ui.Run();
    }
    catch (const GameRuleException& error)
    {
        std::cerr << "Ошибка игры: " << error.what() << '\n';
        result = 1;
    }

#ifdef _WIN32
    std::cout.flush();
    if (useColor)
    {
        SetConsoleMode(output, oldMode);
    }
    if (oldCodePage != 0)
    {
        SetConsoleOutputCP(oldCodePage);
    }
#endif
    return result;
}
