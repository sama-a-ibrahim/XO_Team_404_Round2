#pragma once
#include "Game_Session.h"
#include "SUS_Game.h"
#include <array>
#include <memory>
#include <string>
#include <vector>


class SUSSession : public GameSession {
    std::shared_ptr<sus::SUSBoard> sus_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::unique_ptr<bgf::GameEngine<char>> engine;
    char letters[2];   

public:
    SUSSession(std::shared_ptr<sus::SUSBoard> b,
               std::array<std::shared_ptr<bgf::Player<char>>, 2> p,
               char first_letter, char second_letter)
        : sus_board(std::move(b)),
          players(std::move(p)),
          engine(std::make_unique<bgf::GameEngine<char>>(sus_board, players)),
          letters{ first_letter, second_letter } {}

    int rows() const override { return engine->get_board().get_rows(); }
    int cols() const override { return engine->get_board().get_columns(); }

    std::string cell_text(int r, int c) const override {
        char ch = engine->get_board().get_display_matrix()[r][c];
        return (ch == ' ' || ch == '\0') ? std::string() : std::string(1, ch);
    }

    
    bool human_click(int r, int c) override {
        if (is_over() || !current_is_human()) return false;
        return engine->submit_move(bgf::Move<char>(r, c, letters[current_index()]));
    }

    bool step_ai() override { return engine->step_ai(); }
    bool is_over() const override { return engine->get_status() != bgf::GameStatus::IN_PROGRESS; }
    bgf::GameStatus status() const override { return engine->get_status(); }

    
    std::string status_message() const override {
        if (is_over()) return engine->get_status_message();
        return players[0]->get_name() + " (" + letters[0] + "): " + std::to_string(sus_board->get_p1_score()) +
               "  |  " + players[1]->get_name() + " (" + letters[1] + "): " + std::to_string(sus_board->get_p2_score());
    }

    int current_index() const override {
        return (&engine->get_current_player() == players[0].get()) ? 0 : 1;
    }
    std::string current_name() const override { return engine->get_current_player().get_name(); }
    bool current_is_human() const override {
        return engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }

    
    char player_symbol(int index) const override { return letters[index]; }

    int winner_index() const override {
        bgf::GameStatus s = engine->get_status();
        if (s == bgf::GameStatus::IN_PROGRESS || s == bgf::GameStatus::DRAW) return -1;
        int cur = current_index();   
        return (s == bgf::GameStatus::WIN) ? cur : 1 - cur;   
    }

    std::vector<CellPos> highlight() const override { return {}; }
};

inline std::unique_ptr<GameSession> create_sus(const PlayerSetup& a, const PlayerSetup& b) {
    
    char letterA = (a.symbol == 'X') ? 'S' : 'U';
    char letterB = (letterA == 'S') ? 'U' : 'S';

    
    auto make_player = [&](const PlayerSetup& s, char id) -> std::shared_ptr<bgf::Player<char>> {
        if (s.type == bgf::PlayerType::AI)
            return std::make_shared<sus::SUSAIPlayer>(s.name, id, letterA, letterB);
        char letter = (id == '1') ? letterA : letterB;
        return std::make_shared<sus::SUSFixedPlayer>(s.name, id, s.type, letter);
    };

    return std::make_unique<SUSSession>(
        std::make_shared<sus::SUSBoard>(letterA, letterB),
        std::array<std::shared_ptr<bgf::Player<char>>, 2>{ make_player(a, '1'), make_player(b, '2') },
        letterA, letterB);
}