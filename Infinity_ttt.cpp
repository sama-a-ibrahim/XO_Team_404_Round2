#include "Infinity_ttt.h"

namespace infinity_ttt {

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
        return false;                         

    Record rec{ x, y, false, 0, 0, BLANK };


    if (static_cast<int>(alive.size()) >= MAX_MARKS) {
        auto oldest = alive.front();
        rec.removed = true;
        rec.rx = oldest.first;
        rec.ry = oldest.second;
        rec.rsym = board[oldest.first][oldest.second];
        board[oldest.first][oldest.second] = BLANK;
        alive.erase(alive.begin());
    }

    board[x][y] = move.get_symbol();
    alive.emplace_back(x, y);
    log.push_back(rec);
    ++n_moves;
    return true;
}

bool InfinityBoard::undo_move(const bgf::Move<char>& move) {
    if (log.empty()) return false;
    Record rec = log.back();
    if (rec.x != move.get_x() || rec.y != move.get_y()) return false;  

    log.pop_back();
    board[rec.x][rec.y] = BLANK;
    alive.pop_back();

    if (rec.removed) {                 
        board[rec.rx][rec.ry] = rec.rsym;
        alive.insert(alive.begin(), { rec.rx, rec.ry });
    }
    --n_moves;
    return true;
}

bool InfinityBoard::has_line(char s) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true; 
    }
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||         
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);            
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool InfinityBoard::is_draw(const bgf::Player<char>&) const {
    return false;                            
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}

} 