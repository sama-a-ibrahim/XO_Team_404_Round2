#include "Numerical_AI.h"
#include <vector>

using namespace bgf;
namespace numerical_ttt {
    NumericalAIPlayer::NumericalAIPlayer(std::string name, int symbol): Player<int>(name, symbol, PlayerType::AI) {}

    std::optional<Move<int>> NumericalAIPlayer::choose_move() {
        const Board<int>* board = get_board_ptr();
        if (!board) {
            return std::nullopt;
        }

        std::vector<Move<int>> valid_moves = board->get_valid_moves(symbol);
        if (valid_moves.empty()) {
            return std::nullopt;
        }
        Player<int> opponent("Opponent", (symbol == 1) ? 2 : 1, PlayerType::HUMAN);
        for (const auto& move : valid_moves) {
            auto copy_board = board->clone();
            if (!copy_board) break;
            copy_board->update_board(move);
        }
        std::vector<Move<int>> safe_moves;
        for (const auto& move : valid_moves) {
            auto copy_board = board->clone();
            if (!copy_board) break;
            copy_board->update_board(move);
            bool opponent_can_win = false;
            for (const auto& opp_move : copy_board->get_valid_moves(opponent.get_symbol())) {
                auto copy_board_opp = copy_board->clone();
                if (!copy_board_opp) break;
                copy_board_opp->update_board(opp_move);
                if (copy_board_opp->is_win(opponent)) {
                    opponent_can_win = true;
                    break;
                }
            }
            if (!opponent_can_win) {
                safe_moves.push_back(move);
            }
        }
        const std::vector<Move<int>>& moves_to_consider = safe_moves.empty() ? valid_moves : safe_moves;
        std::uniform_int_distribution<std::size_t> dist(0, moves_to_consider.size() - 1);
        return moves_to_consider[dist(rng)];
    }
}