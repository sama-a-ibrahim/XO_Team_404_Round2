#pragma once
#include "GUI_Players.h"
#include "Word_ttt.h"     
#include "Word_AI.h"      
#include <cctype>
#include <string>

class WordSession : public GameSession {
    std::shared_ptr<WordBoard> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::unique_ptr<bgf::GameEngine<char>> engine;
    char letter = 'A';        
    bool dict_ok = true;

    bool is_word(const std::string& w) const {
        std::string r(w.rbegin(), w.rend());
        return WordDictionary::contains(w) || WordDictionary::contains(r);
    }

public:
    WordSession(std::shared_ptr<WordBoard> b, std::array<std::shared_ptr<bgf::Player<char>>, 2> p, bool dictionary_loaded)
        : board(std::move(b)), players(std::move(p)), dict_ok(dictionary_loaded),
          engine(std::make_unique<bgf::GameEngine<char>>(board, players, nullptr)) {}

    int rows() const override { return 3; }
    int cols() const override { return 3; }

    std::string cell_text(int r, int c) const override {
        char ch = engine->get_board().get_display_matrix()[r][c];
        return ch == ' ' ? std::string() : std::string(1, ch);
    }

    bool human_click(int r, int c) override {
        if (is_over() || !current_is_human()) return false;
        return engine->submit_move(bgf::Move<char>(r, c, letter));
    }
    bool step_ai() override { return engine->step_ai(); }

    // typing a letter chooses it
    bool key_char(char c) override {
        if (!std::isalpha(static_cast<unsigned char>(c))) return false;
        letter = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        return true;
    }

    bool is_over() const override { return engine->get_status() != bgf::GameStatus::IN_PROGRESS; }
    bgf::GameStatus status() const override { return engine->get_status(); }
    std::string status_message() const override {
        if (!dict_ok) return "dic.txt not found - put it next to the program";
        return engine->get_status_message();
    }

    int current_index() const override {
        return (&engine->get_current_player() == players[0].get()) ? 0 : 1;
    }

    std::string current_name() const override {
        std::string n = engine->get_current_player().get_name();
        if (!dict_ok) n = "[no dic.txt] " + n;
        if (current_is_human() && !is_over()) n += std::string("  [letter: ") + letter + "]";
        return n;
    }
    bool current_is_human() const override {
        return engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }
    char player_symbol(int index) const override { return players[index]->get_symbol(); }

    int winner_index() const override {
        return engine->get_status() == bgf::GameStatus::WIN ? current_index() : -1;
    }

    
    std::vector<CellPos> highlight() const override {
        if (engine->get_status() != bgf::GameStatus::WIN) return {};
        const CellPos lines[8][3] = {
            {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}},
            {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},
            {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}} };
        for (const auto& ln : lines) {
            std::string w;
            for (const auto& p : ln) w += cell_text(p.first, p.second);
            if (w.size() == 3 && is_word(w)) return { ln[0], ln[1], ln[2] };
        }
        return {};
    }
};

inline std::unique_ptr<GameSession> create_word(const PlayerSetup& a, const PlayerSetup& b) {
    bool ok = WordDictionary::is_loaded() || WordDictionary::load("dic.txt") || WordDictionary::load("../dic.txt");
    auto board = std::make_shared<WordBoard>();
    return std::make_unique<WordSession>(
        board,
        std::array<std::shared_ptr<bgf::Player<char>>, 2>{
            make_gui_player<WordSmartPlayer>(a), make_gui_player<WordSmartPlayer>(b) },
        ok);
}
