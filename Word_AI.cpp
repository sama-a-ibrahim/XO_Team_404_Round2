#include "Word_AI.h"
#include <algorithm>
#include <limits>
using namespace std;

WordSmartPlayer::WordSmartPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {
}

int WordSmartPlayer::search(WordBoard& b, int depth, int alpha, int beta, bool maximizing) const {
    if (depth == 0 || b.get_n_moves() == 9) return 0;

    int best = maximizing ? numeric_limits<int>::min() : numeric_limits<int>::max();

    for (int x = 0; x < 3; ++x)
        for (int y = 0; y < 3; ++y) {
            if (b.get_cell(x, y) != ' ') continue;

            for (char ch = 'A'; ch <= 'Z'; ++ch) {
                bgf::Move<char> m(x, y, ch);
                b.update_board(m);

                int score;
                if (b.completes_word_at(x, y))
                    score = maximizing ? (10 + depth) : -(10 + depth);
                else
                    score = search(b, depth - 1, alpha, beta, !maximizing);

                b.undo_move(m);

                if (maximizing) { best = max(best, score); alpha = max(alpha, best); }
                else            { best = min(best, score); beta  = min(beta, best); }
                if (beta <= alpha) return best;
            }
        }
    return best;
}

optional<bgf::Move<char>> WordSmartPlayer::choose_move() {
    const bgf::Board<char>* real = get_board_ptr();
    if (!real) return nullopt;

    unique_ptr<bgf::Board<char>> copy = real->clone(); 
    WordBoard* sim = dynamic_cast<WordBoard*>(copy.get());
    if (!sim) return nullopt;

    int best_score = numeric_limits<int>::min();
    vector<bgf::Move<char>> best_moves;

    for (int x = 0; x < 3; ++x)
        for (int y = 0; y < 3; ++y) {
            if (sim->get_cell(x, y) != ' ') continue;

            for (char ch = 'A'; ch <= 'Z'; ++ch) {
                bgf::Move<char> m(x, y, ch);
                sim->update_board(m);

                int score;
                if (sim->completes_word_at(x, y)) score = 10 + DEPTH;          
                else score = search(*sim, DEPTH - 1,
                                    numeric_limits<int>::min(), numeric_limits<int>::max(), false);

                sim->undo_move(m);

                if (score > best_score) { best_score = score; best_moves.clear(); best_moves.push_back(m); }
                else if (score == best_score) best_moves.push_back(m);
            }
        }

    if (best_moves.empty()) return nullopt;
    uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];   
}