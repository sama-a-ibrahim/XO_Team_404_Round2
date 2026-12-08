#pragma once

#include "BoardGame_Framework.h"
#include <optional>
#include <string>

using namespace bgf;

namespace misere_ttt {

    class MisereMinimaxPlayer : public Player<char> {
    private:
        char opponent_symbol() const;
        int minimax(Board<char>& sim_board, int depth, bool is_maximizing) const;

    public:
        MisereMinimaxPlayer(std::string name, char symbol);
        std::optional<Move<char>> choose_move() override;
    };
}