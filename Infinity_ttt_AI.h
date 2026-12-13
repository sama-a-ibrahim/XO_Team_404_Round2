#pragma once

#include "BoardGame_Framework.h"
#include <optional>
#include <string>

namespace infinity_ttt {

    class InfinityAIPlayer : public bgf::Player<char> {
    private:
        static constexpr int WIN_SCORE = 100000;
        int max_depth;

        char opponent_symbol() const;
        int evaluate(const bgf::Board<char>& b) const;
        int search(const bgf::Board<char>& b, int depth, bool maximizing, int alpha, int beta) const;

    public:
        InfinityAIPlayer(std::string name, char symbol, int depth = 6);
        std::optional<bgf::Move<char>> choose_move() override;
    };

}