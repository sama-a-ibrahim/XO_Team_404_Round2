#include "Misere_ttt_AI.h"
#include <limits>
#include <algorithm>

namespace misere_ttt {
    MisereMinimaxPlayer::MisereMinimaxPlayer(std::string name, char symbol) : Player<char>(name, symbol, PlayerType::AI) {}
    
    char MisereMinimaxPlayer::opponent_symbol() const {
        return (symbol == 'X') ? 'O' : 'X';
    }

    int MisereMinimaxPlayer::minimax(Board<char>& sim_board, int depth, bool is_maximizing) const{
        Player<char> self_probe(this->get_name(), this->get_symbol(), PlayerType::AI);
        Player<char> opponent_probe("Opponent", opponent_symbol(), PlayerType::AI);

        if (sim_board.is_lose(self_probe)) return depth - 10;
        if (sim_board.is_lose(opponent_probe)) return 10 - depth;
        if (sim_board.is_draw(self_probe)) return 0;

        if (is_maximizing) {
            int best_score = std::numeric_limits<int>::min();
            for (const auto& move : sim_board.get_valid_moves(symbol)) {
                sim_board.update_board(move);
                best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
                sim_board.undo_move(move);
            }
            return best_score;
        } else {
            int best_score = std::numeric_limits<int>::max();
            for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
                sim_board.update_board(move);
                best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
                sim_board.undo_move(move);
            }
            return best_score;
        }
    }

    std::optional<Move<char>> MisereMinimaxPlayer::choose_move(){
        const Board<char>* board = this->get_board_ptr();
        if (!board ) return std::nullopt;

        std::unique_ptr<Board<char>> sim_board = board->clone();
        if (!sim_board) return std::nullopt;

        std::vector<Move<char>> valid_moves = sim_board->get_valid_moves(symbol);
        if (valid_moves.empty()) return std::nullopt;

        int best_score = std::numeric_limits<int>::min();
        std::optional<Move<char>> best_move = std::nullopt;

        for (const auto& move : valid_moves) {
            sim_board->update_board(move);
            int score = minimax(*sim_board, 0, false);
            sim_board->undo_move(move);

            if (score > best_score) {
                best_score = score;
                best_move = move;
            }
        }
        return best_move;
    }
}