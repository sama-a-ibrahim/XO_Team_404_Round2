#include "5x5_ttt.h"
using namespace std;

FiveBoard::FiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

int FiveBoard::count_threes(char s) const {

    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };
    int total = 0;

    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            for (int d = 0; d < 4; ++d) {
                int r2 = r + 2 * dr[d];
                int c2 = c + 2 * dc[d];
                if (!in_bounds(r2, c2)) continue;  

                if (board[r][c] == s &&
                    board[r + dr[d]][c + dc[d]] == s &&
                    board[r2][c2] == s)
                    ++total;
            }
    return total;
}

bool FiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (n_moves >= MAX_MOVES) return false;                 
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool FiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool FiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;
    char s = player.get_symbol();
    return count_threes(s) > count_threes(other(s));
}

bool FiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;
    char s = player.get_symbol();
    return count_threes(s) < count_threes(other(s));
}

bool FiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;
    char s = player.get_symbol();
    return count_threes(s) == count_threes(other(s));
}

unique_ptr<bgf::Board<char>> FiveBoard::clone() const {
    return make_unique<FiveBoard>(*this);
}

vector<bgf::Move<char>> FiveBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    if (n_moves >= MAX_MOVES) return moves;

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}