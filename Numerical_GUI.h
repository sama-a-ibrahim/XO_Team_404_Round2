#pragma once
#include "Game_Session.h"
#include "Numerical_ttt.h"
#include "Numerical_AI.h"
#include <array>
#include <memory>
#include <string>
#include <vector>

class NumericalSession : public GameSession {
    std::shared_ptr<numerical_ttt::NumericalBoard> num_board;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;
    std::unique_ptr<bgf::GameEngine<int>> engine;
    int pending = 0;   

    
    void refresh_pending() {
        if (is_over()) { pending = 0; return; }
        std::vector<int> avail = num_board->get_available_numbers(current_index() + 1);
        pending = avail.empty() ? 0 : avail.front();
    }

public:
    NumericalSession(std::shared_ptr<numerical_ttt::NumericalBoard> b,
                     std::array<std::shared_ptr<bgf::Player<int>>, 2> p)
        : num_board(std::move(b)),
          players(std::move(p)),
          engine(std::make_unique<bgf::GameEngine<int>>(num_board, players)) {
        refresh_pending();
    }
    
    bool set_pending_number(int n) {
        if (is_over() || !current_is_human()) return false;
        for (int a : num_board->get_available_numbers(current_index() + 1))
            if (a == n) { pending = n; return true; }
        return false;
    }

    std::vector<int> pool_numbers(int player) const override {
    return player == 0 ? std::vector<int>{1,3,5,7,9} : std::vector<int>{2,4,6,8};
    }
    
    bool number_used(int n) const override { return num_board->is_number_used(n); }
    int  pending_number() const override { return pending; }
    bool set_number(int n) override { return set_pending_number(n); }

    int rows() const override { return engine->get_board().get_rows(); }
    int cols() const override { return engine->get_board().get_columns(); }

    std::string cell_text(int r, int c) const override {
        int v = engine->get_board().get_display_matrix()[r][c];
        return (v == 0) ? std::string() : std::to_string(v);
    }

    bool human_click(int r, int c) override {
        if (is_over() || !current_is_human() || pending == 0) return false;
        bool ok = engine->submit_move(bgf::Move<int>(r, c, pending));
        if (ok) refresh_pending();
        return ok;
    }

    bool step_ai() override {
        bool ok = engine->step_ai();   
        if (ok) refresh_pending();
        return ok;
    }

    bool is_over() const override { return engine->get_status() != bgf::GameStatus::IN_PROGRESS; }
    bgf::GameStatus status() const override { return engine->get_status(); }

    std::string status_message() const override {
        if (is_over()) return engine->get_status_message();
        if (!current_is_human()) return current_name() + " is thinking...";
        std::string s = current_name() + ": number " + std::to_string(pending) + "  (press ";
        std::vector<int> avail = num_board->get_available_numbers(current_index() + 1);
        for (size_t i = 0; i < avail.size(); ++i) {
            if (i) s += ",";
            s += std::to_string(avail[i]);
        }
        return s + " to change)";
    }

    int current_index() const override {
        return (&engine->get_current_player() == players[0].get()) ? 0 : 1;
    }
    std::string current_name() const override { return engine->get_current_player().get_name(); }
    bool current_is_human() const override {
        return engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }

    
    char player_symbol(int index) const override { return static_cast<char>('1' + index); }

    int winner_index() const override {
        bgf::GameStatus s = engine->get_status();
        if (s == bgf::GameStatus::IN_PROGRESS || s == bgf::GameStatus::DRAW) return -1;
        int cur = current_index();   
        return (s == bgf::GameStatus::WIN) ? cur : 1 - cur;
    }

    std::vector<CellPos> highlight() const override {
        if (engine->get_status() != bgf::GameStatus::WIN &&
            engine->get_status() != bgf::GameStatus::LOSE) return {};
        const auto m = engine->get_board().get_display_matrix();
        const CellPos L[8][3] = {
            {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}},
            {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},
            {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}} };
        for (const auto& ln : L) {
            int a = m[ln[0].first][ln[0].second], b = m[ln[1].first][ln[1].second], c = m[ln[2].first][ln[2].second];
            if (a && b && c && a + b + c == 15) return { ln[0], ln[1], ln[2] };
        }
        return {};
    }
};

inline std::unique_ptr<GameSession> create_numerical(const PlayerSetup& a, const PlayerSetup& b) {
    
    auto make_player = [](const PlayerSetup& s, int id) -> std::shared_ptr<bgf::Player<int>> {
        if (s.type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<int>>(s.name, id);
        if (s.type == bgf::PlayerType::AI)
            return std::make_shared<numerical_ttt::NumericalAIPlayer>(s.name, id);
        return std::make_shared<bgf::Player<int>>(s.name, id, bgf::PlayerType::HUMAN);
    };

    return std::make_unique<NumericalSession>(
        std::make_shared<numerical_ttt::NumericalBoard>(),
        std::array<std::shared_ptr<bgf::Player<int>>, 2>{ make_player(a, 1), make_player(b, 2) });
}