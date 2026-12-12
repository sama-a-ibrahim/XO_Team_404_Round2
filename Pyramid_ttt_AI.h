#pragma once
#include "BoardGame_Framework.h"
#include <optional>
#include <string>

using namespace bgf;

namespace pyramid_ttt {

    class PyramidAIPlayer : public Player<char> {
    private:
        char opponent_symbol() const;
        int minimax(Board<char>& sim_board, int alpha, int beta, int depth, bool is_maximizing) const;
        static constexpr int max_depth = 9;      
        int evaluate(const Board<char>& b) const;

    public:
        PyramidAIPlayer(std::string name, char symbol);
        std::optional<Move<char>> choose_move() override;
    };

}
