#pragma once

#include "BoardGame_Framework.h"
#include "Numerical_ttt.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>


using namespace bgf;
namespace numerical_ttt {

    class NumericalConsoleUI : public ConsoleUI<int> {
    public:
        NumericalConsoleUI();

        std::array<std::shared_ptr<Player<int>>, 2> setup_players() override;
        std::optional<Move<int>> get_human_move(const Player<int>& player) override;
        //void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override;

    };

}