#include "5x5_AI.h"
#include <algorithm>
#include <limits>
using namespace std;

FiveSmartPlayer::FiveSmartPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {
}

int FiveSmartPlayer::evaluate(const FiveBoard& b) const {
    return b.count_threes(symbol) - b.count_threes(opponent_symbol());
}

int FiveSmartPlayer::alphabeta(FiveBoard& b, int depth, int alpha, int beta, bool maximizing) const {
    char turn = maximizing ? symbol : opponent_symbol();
    vector<bgf::Move<char>> moves = b.get_valid_moves(turn);

    if (depth == 0 || moves.empty())
        return evaluate(b);

    if (maximizing) {
        int best = numeric_limits<int>::min();
        for (const auto& m : moves) {
            b.update_board(m);
            best = max(best, alphabeta(b, depth - 1, alpha, beta, false));
            b.undo_move(m);
            alpha = max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = numeric_limits<int>::max();
        for (const auto& m : moves) {
            b.update_board(m);
            best = min(best, alphabeta(b, depth - 1, alpha, beta, true));
            b.undo_move(m);
            beta = min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

optional<bgf::Move<char>> FiveSmartPlayer::choose_move() {
    const bgf::Board<char>* real = get_board_ptr();
    if (!real) return nullopt;

    unique_ptr<bgf::Board<char>> copy = real->clone();  
    FiveBoard* sim = dynamic_cast<FiveBoard*>(copy.get());
    if (!sim) return nullopt;

    vector<bgf::Move<char>> candidates = sim->get_valid_moves(symbol);
    if (candidates.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    vector<bgf::Move<char>> best_moves;

    for (const auto& m : candidates) {
        sim->update_board(m);
        int score = alphabeta(*sim, DEPTH - 1,
            numeric_limits<int>::min(), numeric_limits<int>::max(), false);
        sim->undo_move(m);

        if (score > best_score) { best_score = score; best_moves.clear(); best_moves.push_back(m); }
        else if (score == best_score) best_moves.push_back(m);
    }

    uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];   
}