#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>


class WordDictionary {
private:
    static std::unordered_set<std::string>& words();

public:
    static bool load(const std::string& path);     
    static bool contains(const std::string& word);  
    static bool is_loaded();
};

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr bool ALLOW_REVERSE = true;  

    bool word_on_line(int r, int c, int dr, int dc) const;

public:
    WordBoard();

    bool has_word() const;                      
    bool completes_word_at(int x, int y) const;   

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
