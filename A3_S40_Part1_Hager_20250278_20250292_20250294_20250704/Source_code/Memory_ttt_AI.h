#pragma once
#include "BoardGame_Framework.h"
#include<array>
#include<string>
#include<optional>
#include<random>
#include<utility>

class MemoryAIPlayer : public bgf:: Player<char> {
    private:
    using Grid = std:: array<std::array<bool , 3 > ,3>;
    std::mt19937 rng { std::random_device{} () };
    std::optional<std::pair<int, int>> find_completing_cell(
    char who, const std::vector<std::vector<char>>& m, const Grid& empty) const;

    public:
    MemoryAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};
