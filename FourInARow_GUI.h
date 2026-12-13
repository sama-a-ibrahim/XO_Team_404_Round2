#pragma once
#include "Game_Session.h"
#include "FourInARow.h"
#include <array>
#include <memory>
#include <string>
#include <vector>


class FourInARowSession : public GameSession {
    std::shared_ptr<bgf::Board<char>> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::unique_ptr<bgf::GameEngine<char>> engine;

public:
    FourInARowSession(std::shared_ptr<bgf::Board<char>> b,
                      std::array<std::shared_ptr<bgf::Player<char>>, 2> p)
        : board(std::move(b)),
          players(std::move(p)),
          engine(std::make_unique<bgf::GameEngine<char>>(board, players)) {}

    int rows() const override { return engine->get_board().get_rows(); }
    int cols() const override { return engine->get_board().get_columns(); }

    std::string cell_text(int r, int c) const override {
        char ch = engine->get_board().get_display_matrix()[r][c];
        return (ch == ' ' || ch == '\0') ? std::string() : std::string(1, ch);
    }

    
    bool human_click(int /*row*/, int col) override {
        if (is_over() || !current_is_human()) return false;
        char sym = engine->get_current_player().get_symbol();
        return engine->submit_move(bgf::Move<char>(0, col, sym));
    }

    bool step_ai() override { return engine->step_ai(); }
    bool is_over() const override { return engine->get_status() != bgf::GameStatus::IN_PROGRESS; }
    bgf::GameStatus status() const override { return engine->get_status(); }
    std::string status_message() const override { return engine->get_status_message(); }

    int current_index() const override {
        return (&engine->get_current_player() == players[0].get()) ? 0 : 1;
    }
    std::string current_name() const override { return engine->get_current_player().get_name(); }
    bool current_is_human() const override {
        return engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }
    char player_symbol(int index) const override { return players[index]->get_symbol(); }

    int winner_index() const override {
        bgf::GameStatus s = engine->get_status();
        if (s == bgf::GameStatus::IN_PROGRESS || s == bgf::GameStatus::DRAW) return -1;
        int cur = current_index();   // الـ Engine مبيبدّلش الدور بعد الفوز
        return (s == bgf::GameStatus::WIN) ? cur : 1 - cur;
    }

    std::vector<CellPos> highlight() const override { return {}; }
};

inline std::unique_ptr<GameSession> create_four_in_a_row(const PlayerSetup& a, const PlayerSetup& b) {
    auto make_player = [](const PlayerSetup& s, char sym) -> std::shared_ptr<bgf::Player<char>> {
        if (s.type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(s.name, sym);
        if (s.type == bgf::PlayerType::AI)
            return std::make_shared<four_in_a_row::FourInARowMinimaxPlayer>(s.name, sym);
        return std::make_shared<bgf::Player<char>>(s.name, sym, bgf::PlayerType::HUMAN);
    };

    char symA = a.symbol;
    char symB = (b.symbol == symA) ? ((symA == 'X') ? 'O' : 'X') : b.symbol;

    return std::make_unique<FourInARowSession>(
        std::make_shared<four_in_a_row::FourInARowBoard>(),
        std::array<std::shared_ptr<bgf::Player<char>>, 2>{ make_player(a, symA), make_player(b, symB) });
}