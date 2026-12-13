#include "FourXFour_ttt_AI.h"
#include <algorithm>
#include <memory>
#include <vector>

namespace fourxfour_ttt {
    FourAIPlayer::FourAIPlayer(std::string name, char symbol) : Player<char>(name, symbol, PlayerType::AI) {}
    char FourAIPlayer::opponent_symbol() const {
        return (symbol == 'X') ? 'O' : 'X';
    }
    int FourAIPlayer::evaluate(const Board<char>& b) const {
        Player<char> opponent("opponent", opponent_symbol(), PlayerType::HUMAN);

        if (b.is_win(*this)) return 100;
        if (b.is_win(opponent)) return -100;
        return 0;
    }
    int FourAIPlayer::minimax(Board<char>& sim_board, int alpha, int beta, int depth, bool is_maximizing) const {
        int score = evaluate(sim_board);
        if (score == 100) return 100 + depth;      
        if (score == -100) return -100 - depth;     
        if (depth == 0) return 0;                   

        char current = is_maximizing ? symbol : opponent_symbol();
        std::vector<Move<char>> moves = sim_board.get_valid_moves(current);
        if (moves.empty()) return 0;                // nobody can move
        if (is_maximizing) {
            int best = -1000;
            for (const auto& m : moves) {
                sim_board.update_board(m);                                   
                int value = minimax(sim_board, alpha, beta, depth - 1, false);
                sim_board.undo_move(m);                                      
                best = std::max(best, value);
                alpha = std::max(alpha, best);
                if (beta <= alpha) break;                                  
            }
            return best;
        }
        else {
            int best = 1000;
            for (const auto& m : moves) {
                sim_board.update_board(m);
                int value = minimax(sim_board, alpha, beta, depth - 1, true);
                sim_board.undo_move(m);
                best = std::min(best, value);
                beta = std::min(beta, best);
                if (beta <= alpha) break;
            }
            return best;
        }
    }

    std::optional<Move<char>> FourAIPlayer::choose_move() {
        const Board<char>* real_board = get_board_ptr();
        if (!real_board) return std::nullopt;
        std::unique_ptr<Board<char>> sim_board = real_board->clone();     // work on a copy
        std::vector<Move<char>> moves = sim_board->get_valid_moves(symbol);
        if (moves.empty()) return std::nullopt;

        int best_score = -1000;
        Move<char> best_move = moves[0];

        for (const auto& m : moves) {
            sim_board->update_board(m);                                               
            int score = minimax(*sim_board, -1000, 1000, max_depth - 1, false);          
            sim_board->undo_move(m);                                                     

            if (score > best_score) {                                                    
                best_score = score;
                best_move = m;
            }
        }
        return best_move;
    }

}