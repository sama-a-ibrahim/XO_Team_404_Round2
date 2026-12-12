#pragma once

#include "BoardGame_Framework.h"
#include "5x5_ttt.h"
#include <optional>
#include <random>
#include <string>

class FiveSmartPlayer : public bgf::Player<char> {
private:
    static constexpr int DEPTH = 3;
    std::mt19937 rng{ std::random_device{}() };

    int alphabeta(FiveBoard& b, int depth, int alpha, int beta, bool maximizing) const;
    int evaluate(const FiveBoard& b) const;
    char opponent_symbol() const { return symbol == 'X' ? 'O' : 'X'; }

public:
    FiveSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};
