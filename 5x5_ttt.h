#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <vector>

class FiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int  MAX_MOVES = 24;

    static char other(char s) { return s == 'X' ? 'O' : 'X'; }

public:
    FiveBoard();

    int count_threes(char s) const;

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};