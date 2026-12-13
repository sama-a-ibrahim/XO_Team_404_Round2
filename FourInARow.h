#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>
#include <string>

namespace four_in_a_row {

    class FourInARowBoard : public bgf::Board<char> {
    private:
        static constexpr char BLANK = ' ';

        int lowest_free_row(int col) const;  
        int top_piece_row(int col) const;    

    public:
        FourInARowBoard();

        bool update_board(const bgf::Move<char>& move) override;
        bool undo_move(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
    };

    class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
    public:
        FourInARowConsoleUI();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };
        class FourInARowMinimaxPlayer : public bgf::Player<char> {
    private:
        static constexpr int WIN_SCORE = 100000;
        int max_depth;

        char opponent_symbol() const;
        int score_window(int mine, int theirs) const;
        int evaluate(const bgf::Board<char>& b) const;
        int minimax(bgf::Board<char>& b, int depth, int alpha, int beta, bool maximizing) const;

    public:
        FourInARowMinimaxPlayer(std::string name, char symbol, int depth = 5);

        std::optional<bgf::Move<char>> choose_move() override;
    };

}