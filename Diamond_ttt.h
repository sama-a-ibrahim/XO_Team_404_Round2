#pragma once
#include "BoardGame_Framework.h"
#include "Diamond_ttt_AI.h"
#include <memory>
#include <vector>
#include <optional>
#include <array>
#include <iostream>
#include <string>
#include <limits>

using namespace bgf;

namespace diamond_ttt{
    class DiamondBoard : public Board<char> {
    private:
        static constexpr char BLANK = ' ';
        static constexpr int SIZE = 5;

        int line_length(char s, int x, int y, int dx, int dy) const;
        bool has_line_of_length(char s, int dx, int dy, int min_len) const;

    public:
        DiamondBoard();
        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;
        bool undo_move(const Move<char>& move) override;

        bool is_valid_move(int x, int y) const;

        std::vector<Move<char>> get_valid_moves(char symbol) const override;
        std::unique_ptr<Board<char>> clone() const override;
    };

    class DiamondConsoleUI : public ConsoleUI<char> {
    public:
        DiamondConsoleUI();
        std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
        std::optional<Move<char>> get_human_move(const Player<char>& player) override;  
        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    };
}
