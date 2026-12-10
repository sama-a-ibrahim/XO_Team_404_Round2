#pragma once

#include "BoardGame_Framework.h"
#include <optional>
#include <string>

using namespace bgf;

namespace diamond_ttt{
    
    class DiamondMinimaxPlayer : public Player<char>{
    private:
        char opponent_symbol() const;
        int minimax(Board<char>& sim_board, int alpha, int beta, int depth, bool is_maximizing) const;
        static constexpr int max_depth = 3;
        int evaluate (const Board<char>& b) const;

    public:
        DiamondMinimaxPlayer(std::string name, char symbol);
        std::optional<Move<char>> choose_move() override;
    };
}