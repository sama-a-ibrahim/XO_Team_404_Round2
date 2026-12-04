#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace numerical_ttt {

    class NumericalBoard : public bgf::Board<int> {
    private:
        static constexpr int BLANK = 0;
        std::array<bool, 10> used_numbers{};
        int last_move_x = -1;
        int last_move_y = -1;
        int last_player_id = 0;

        bool is_valid_number_for_turn(int num, int move_num) const;
        bool has_line_sum_15(int x, int y) const;

    public:
        NumericalBoard();

        bool is_number_used(int num) const;
        std::vector<int> get_available_numbers(int player_id) const;

        bool update_board(const bgf::Move<int>& move) override;
        bool undo_move(const bgf::Move<int>& move) override;
        bool is_win(const bgf::Player<int>& player) const override;
        bool is_draw(const bgf::Player<int>& player) const override;
        std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
        std::unique_ptr<bgf::Board<int>> clone() const override;
    };

    class NumericalRandomPlayer : public bgf::Player<int> {
    public:
        NumericalRandomPlayer(std::string name, int symbol);
        std::optional<bgf::Move<int>> choose_move() override;
    };

}