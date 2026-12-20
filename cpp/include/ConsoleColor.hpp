#pragma once

#include <string_view>

namespace Color
{
    inline std::string_view Reset{};
    inline std::string_view Red{};
    inline std::string_view Green{};
    inline std::string_view Yellow{};
    inline std::string_view Cyan{};

    inline void Enable()
    {
        Reset  = "\x1b[0m";
        Red    = "\x1b[91m";
        Green  = "\x1b[92m";
        Yellow = "\x1b[93m";
        Cyan   = "\x1b[96m";
    }
}
