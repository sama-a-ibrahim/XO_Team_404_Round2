#include "Diamond_ttt_AI.h"
#include <algorithm>
#include <limits>
#include <memory>
#include <vector>
#include <cstdlib>

namespace diamond_ttt{

    DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol) : Player<char>(name, symbol, PlayerType::AI) {}
    
    char DiamondMinimaxPlayer::opponent_symbol() const {
        return (symbol == 'X') ? 'O' : 'X';
    }
    int DiamondMinimaxPlayer::evaluate(const Board<char>& b) const {
        int score = 0;
        char opp = opponent_symbol();
        for (int i = 0; i < b.get_rows(); ++i) {
            for (int j = 0; j < b.get_columns(); ++j) {
                char c = b.get_cell(i, j);
                if (c == ' ') continue;
                int weight = 3 - std::max(std::abs(i - 2), std::abs(j - 2));
                if (c == symbol) score += weight;
                else if (c == opp) score -= weight;
            }
        }
        return score;
    }
    int DiamondMinimaxPlayer::minimax(Board<char>& sim_board, int alpha, int beta, int depth, bool is_maximizing) const {
        Player<char> self_probe(this->name, this->symbol, PlayerType::AI);
        Player<char> opp_probe("Opponent", opponent_symbol(), PlayerType::HUMAN);

        if (sim_board.is_win(self_probe)) return 1000 - depth;
        if (sim_board.is_win(opp_probe))  return depth - 1000;
        if (sim_board.is_draw(self_probe)) return 0;

        if (depth >= max_depth) return evaluate(sim_board);

        if (is_maximizing) {
            int best = std::numeric_limits<int>::min();
            for (const auto& move : sim_board.get_valid_moves(symbol)) {
                sim_board.update_board(move);
                best = std::max(best, minimax(sim_board, depth + 1, alpha, beta, false));
                sim_board.undo_move(move);
                alpha = std::max(alpha, best);
                if (beta <= alpha) break;
            }
            return best;
        } else {
            int best = std::numeric_limits<int>::max();
            for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
                sim_board.update_board(move);
                best = std::min(best, minimax(sim_board, depth + 1, alpha, beta, true));
                sim_board.undo_move(move);
                beta = std::min(beta, best);
                if (beta <= alpha) break;
            }
            return best;
        }
    }
    std::optional<Move<char>> DiamondMinimaxPlayer::choose_move() {
        const Board<char>* board = this->get_board_ptr();
        if (!board) return std::nullopt;

        std::unique_ptr<Board<char>> sim_board = board->clone();
        if (!sim_board) return std::nullopt;

        std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(symbol);
        if (candidates.empty()) return std::nullopt;

        int best_score = std::numeric_limits<int>::min();
        std::optional<Move<char>> best_move = std::nullopt;
        int alpha = std::numeric_limits<int>::min();
        int beta  = std::numeric_limits<int>::max();

        for (const auto& move : candidates) {
            sim_board->update_board(move);
            int score = minimax(*sim_board, 1, alpha, beta, false);
            sim_board->undo_move(move);

            if (score > best_score) {
                best_score = score;
                best_move = move;
            }
            alpha = std::max(alpha, best_score);
        }
        return best_move;
    }
}