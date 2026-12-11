#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <array>
#include <optional>

using namespace bgf;

namespace infinity_ttt{
    class InfinityConsoleUI : public ConsoleUI<char>{
    public:
        InfinityConsoleUI();
        std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
        std::optional<Move<char>> get_human_move(const Player<char>& player) override;
    };
}