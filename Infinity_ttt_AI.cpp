#include "Infinity_ttt_AI.h"
#include <algorithm>
#include <limits>
#include <memory>
#include <vector>

namespace infinity_ttt {

    namespace {
        const int LINES[8][3][2] = {
            {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}},
            {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},
            {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}}
        };
    }

    InfinityAIPlayer::InfinityAIPlayer(std::string name, char symbol, int depth)
        : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI), max_depth(depth) {
    }

    char InfinityAIPlayer::opponent_symbol() const {
        return (symbol == 'X') ? 'O' : 'X';
    }

    
    int InfinityAIPlayer::evaluate(const bgf::Board<char>& b) const {
        const char opp = opponent_symbol();
        int score = 0;

        if (b.get_cell(1, 1) == symbol) score += 3;    
        else if (b.get_cell(1, 1) == opp) score -= 3;

        for (const auto& line : LINES) {
            int mine = 0, theirs = 0;
            for (const auto& cell : line) {
                char ch = b.get_cell(cell[0], cell[1]);
                if (ch == symbol) ++mine;
                else if (ch == opp) ++theirs;
            }
            if (theirs == 0 && mine == 2) score += 10;   
            else if (theirs == 0 && mine == 1) score += 1;
            if (mine == 0 && theirs == 2) score -= 10;   
            else if (mine == 0 && theirs == 1) score -= 1;
        }
        return score;
    }

    
    int InfinityAIPlayer::search(const bgf::Board<char>& b, int depth, bool maximizing, int alpha, int beta) const {
        if (depth == 0) return evaluate(b);

        const char turn = maximizing ? symbol : opponent_symbol();
        bgf::Player<char> mover("mover", turn, bgf::PlayerType::HUMAN);   

        std::vector<bgf::Move<char>> moves = b.get_valid_moves(turn);
        if (moves.empty()) return evaluate(b);

        int best = maximizing ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();
        bool any = false;

        for (const auto& m : moves) {
            std::unique_ptr<bgf::Board<char>> next = b.clone();
            if (!next || !next->update_board(m)) continue;
            any = true;

            int score;
            if (next->is_win(mover)) {
            
                score = maximizing ? (WIN_SCORE + depth) : -(WIN_SCORE + depth);
            }
            else {
                score = search(*next, depth - 1, !maximizing, alpha, beta);
            }

            if (maximizing) {
                best = std::max(best, score);
                alpha = std::max(alpha, best);
            }
            else {
                best = std::min(best, score);
                beta = std::min(beta, best);
            }
            if (alpha >= beta) break; 
        }
        return any ? best : evaluate(b);
    }

    std::optional<bgf::Move<char>> InfinityAIPlayer::choose_move() {
        const bgf::Board<char>* board = get_board_ptr();
        if (!board) return std::nullopt;

        std::vector<bgf::Move<char>> candidates = board->get_valid_moves(symbol);
        if (candidates.empty()) return std::nullopt;

        bgf::Player<char> me("me", symbol, bgf::PlayerType::AI);

        int best_score = std::numeric_limits<int>::min();
        std::optional<bgf::Move<char>> best_move = std::nullopt;

        for (const auto& m : candidates) {
            std::unique_ptr<bgf::Board<char>> next = board->clone();
            if (!next || !next->update_board(m)) continue;

            int score;
            if (next->is_win(me)) {
                score = WIN_SCORE + max_depth; 
            }
            else {
                score = search(*next, max_depth - 1, false,
                    std::numeric_limits<int>::min(),
                    std::numeric_limits<int>::max());
            }

            if (score > best_score) {
                best_score = score;
                best_move = m;
            }
        }
        return best_move ? best_move : std::optional<bgf::Move<char>>(candidates.front());
    }

}