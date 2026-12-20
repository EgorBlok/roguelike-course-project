#pragma once

#include <ostream>
#include <string>
#include <string_view>

class Item
{
public:
    virtual ~Item() = default;
    virtual std::string_view GetName() const = 0;
    virtual std::string GetDescription() const = 0;
};

inline std::ostream& operator<<(std::ostream& out, const Item& item)
{
    return out << item.GetName() << " — " << item.GetDescription();
}
