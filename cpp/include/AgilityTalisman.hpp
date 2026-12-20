#pragma once

#include "ITalisman.hpp"

class AgilityTalisman final : public ITalisman
{
private:
    static constexpr int DODGE_CHANCE = 20;

public:
    std::string_view GetName() const override;
    std::string GetDescription() const override;
    bool TryDodge(int roll) const override;
    std::unique_ptr<ITalisman> Clone() const override;
};
