#pragma once

#include "BoardGame_Framework.h"
#include "Word_ttt.h"
#include <optional>
#include <random>
#include <string>

class WordSmartPlayer : public bgf::Player<char> {
private:
    static constexpr int DEPTH = 3;
    std::mt19937 rng{ std::random_device{}() };

    int search(WordBoard& b, int depth, int alpha, int beta, bool maximizing) const;

public:
    WordSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};