#include "ConsoleUI.hpp"
#include "GameRuleException.hpp"

#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try
    {
        ConsoleUI ui;
        ui.Run();
    }
    catch (const GameRuleException& error)
    {
        std::cerr << "Ошибка игры: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
