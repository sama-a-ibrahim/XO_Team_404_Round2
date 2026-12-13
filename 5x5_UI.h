#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>

class FiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    FiveConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
