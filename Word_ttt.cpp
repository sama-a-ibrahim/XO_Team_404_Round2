#include "Word_ttt.h"
#include <algorithm>
#include <cctype>
#include <fstream>
using namespace std;

unordered_set<string>& WordDictionary::words() {
    static unordered_set<string> w;
    return w;
}

bool WordDictionary::load(const string& path) {
    ifstream file(path);
    if (!file) return false;

    words().clear();
    string line;
    while (getline(file, line)) {
    
        string w;
        for (unsigned char ch : line)
            if (isalpha(ch)) w += static_cast<char>(toupper(ch));
        if (w.size() == 3) words().insert(w);
    }
    return !words().empty();
}

bool WordDictionary::contains(const string& word) {
    return words().count(word) > 0;
}

bool WordDictionary::is_loaded() {
    return !words().empty();
}

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool WordBoard::word_on_line(int r, int c, int dr, int dc) const {
    char a = board[r][c];
    char b = board[r + dr][c + dc];
    char d = board[r + 2 * dr][c + 2 * dc];
    if (a == BLANK || b == BLANK || d == BLANK) return false;  

    string w{ a, b, d };
    if (WordDictionary::contains(w)) return true;
    if (ALLOW_REVERSE) {
        reverse(w.begin(), w.end());
        return WordDictionary::contains(w);
    }
    return false;
}

bool WordBoard::has_word() const {
    for (int i = 0; i < 3; ++i)
        if (word_on_line(i, 0, 0, 1) || word_on_line(0, i, 1, 0)) return true; 
    return word_on_line(0, 0, 1, 1) || word_on_line(0, 2, 1, -1);               
}

bool WordBoard::completes_word_at(int x, int y) const {
    if (word_on_line(x, 0, 0, 1)) return true;                 
    if (word_on_line(0, y, 1, 0)) return true;                 
    if (x == y && word_on_line(0, 0, 1, 1)) return true;        
    if (x + y == 2 && word_on_line(0, 2, 1, -1)) return true;   
    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char ch = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;  
    if (!isalpha(static_cast<unsigned char>(ch))) return false;   

    board[x][y] = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>&) const {
    return has_word();
}

bool WordBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !has_word();
}

unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return make_unique<WordBoard>(*this);
}

vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                for (char ch = 'A'; ch <= 'Z'; ++ch)
                    moves.emplace_back(i, j, ch);
    return moves;
}