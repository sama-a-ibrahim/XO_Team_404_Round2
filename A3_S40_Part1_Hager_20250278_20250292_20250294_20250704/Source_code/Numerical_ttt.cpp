#include "Numerical_ttt.h"
#include <algorithm>
#include <array>
#include <utility>

namespace numerical_ttt {

    namespace {
        constexpr std::array<std::array<std::pair<int, int>, 3>, 8> LINES{{
            {{{0, 0}, {0, 1}, {0, 2}}},
            {{{1, 0}, {1, 1}, {1, 2}}},
            {{{2, 0}, {2, 1}, {2, 2}}},
            {{{0, 0}, {1, 0}, {2, 0}}},
            {{{0, 1}, {1, 1}, {2, 1}}},
            {{{0, 2}, {1, 2}, {2, 2}}},
            {{{0, 0}, {1, 1}, {2, 2}}},
            {{{0, 2}, {1, 1}, {2, 0}}}
        }};
    }

    NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, BLANK) {
        used_numbers.fill(false);
    }

    bool NumericalBoard::is_valid_number_for_turn(int num, int move_num) const {
        if (num < 1 || num > 9) return false;
        if (used_numbers[num]) return false;
        if (move_num % 2 == 1) {
            return (num % 2 == 1);
        }
        return (num % 2 == 0);
    }

    bool NumericalBoard::has_line_sum_15() const {
        for (const auto& ln : LINES) {
            int a = board[ln[0].first][ln[0].second];
            int b = board[ln[1].first][ln[1].second];
            int c = board[ln[2].first][ln[2].second];
            if (a != BLANK && b != BLANK && c != BLANK && (a + b + c == 15)) {
                return true;
            }
        }
        return false;
    }

    bool NumericalBoard::is_number_used(int num) const {
        if (num < 1 || num > 9) return true;
        return used_numbers[num];
    }

    std::vector<int> NumericalBoard::get_available_numbers(int player_id) const {
        std::vector<int> avail;
        for (int num = 1; num <= 9; ++num) {
            if (used_numbers[num]) continue;
            if (player_id == 1 && (num % 2 == 1)) {
                avail.push_back(num);
            } else if (player_id == 2 && (num % 2 == 0)) {
                avail.push_back(num);
            }
        }
        return avail;
    }

    bool NumericalBoard::update_board(const bgf::Move<int>& move) {
        int x = move.get_x();
        int y = move.get_y();
        int num = move.get_symbol();

        if (!in_bounds(x, y)) return false;
        if (board[x][y] != BLANK) return false;

        int next_move_num = n_moves + 1;
        if (!is_valid_number_for_turn(num, next_move_num)) return false;

        board[x][y] = num;
        used_numbers[num] = true;
        n_moves = next_move_num;
        return true;
    }

    bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
        int x = move.get_x();
        int y = move.get_y();
        if (n_moves <= 0) return false;
        if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

        int num = board[x][y];
        board[x][y] = BLANK;
        if (num >= 1 && num <= 9) {
            used_numbers[num] = false;
        }
        --n_moves;
        return true;
    }

    bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    if (!has_line_sum_15()) return false;
    int last_player = (n_moves % 2 == 1) ? 1 : 2;  
    return player.get_symbol() == last_player;
}

    bool NumericalBoard::is_draw(const bgf::Player<int>&) const {
        return (n_moves == rows * columns) && !has_line_sum_15();
    }

    std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
        std::vector<bgf::Move<int>> moves;
        if (n_moves >= rows * columns || has_line_sum_15()) return moves;

        int next_move_num = n_moves + 1;
        int player_id = symbol;
        if (player_id != 1 && player_id != 2) {
            player_id = (next_move_num % 2 == 1) ? 1 : 2;
        }

        std::vector<int> avail = get_available_numbers(player_id);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    for (int num : avail) {
                        if (is_valid_number_for_turn(num, next_move_num)) {
                            moves.emplace_back(i, j, num);
                        }
                    }
                }
            }
        }
        return moves;
    }

    std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
        auto copy = std::make_unique<NumericalBoard>();
        copy->board = this->board;
        copy->n_moves = this->n_moves;
        copy->used_numbers = this->used_numbers;
        return copy;
    }

}