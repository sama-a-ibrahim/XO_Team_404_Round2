#pragma once
#include "Game_Session.h"
#include "FourXFour_ttt.h"
#include "FourXFour_ttt_AI.h"
#include <array>
#include <memory>
#include <string>
#include <vector>

class FourXFourSession : public GameSession {
    std::shared_ptr<bgf::Board<char>> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::unique_ptr<bgf::GameEngine<char>> engine;

    bool has_from = false;
    int from_r = -1, from_c = -1;

    void clear_sel() { has_from = false; from_r = from_c = -1; }

    static std::vector<CellPos> find_line3(const std::vector<std::vector<char>>& m, char s) {
        const int R = static_cast<int>(m.size());
        const int C = R ? static_cast<int>(m[0].size()) : 0;
        const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
        for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c)
        for (auto& d : dirs) {
          std::vector<CellPos> line;
          for (int k = 0; k < 3; ++k) {
            int rr = r + d[0] * k, cc = c + d[1] * k;
            if (rr < 0 || rr >= R || cc < 0 || cc >= C || m[rr][cc] != s) break;
            line.emplace_back(rr, cc);
         }
            if (line.size() == 3) return line;
           }
        return {};
    }

public:
    FourXFourSession(std::shared_ptr<bgf::Board<char>> b,
                     std::array<std::shared_ptr<bgf::Player<char>>, 2> p)
        : board(std::move(b)),
          players(std::move(p)),
          engine(std::make_unique<bgf::GameEngine<char>>(board, players, nullptr)) {}

    int rows() const override { return engine->get_board().get_rows(); }
    int cols() const override { return engine->get_board().get_columns(); }

    std::string cell_text(int r, int c) const override {
        char ch = engine->get_board().get_display_matrix()[r][c];
        return (ch == ' ' || ch == '\0') ? std::string() : std::string(1, ch);
    }

    bool human_click(int r, int c) override {
        if (is_over() || !current_is_human()) return clear_sel(), false;
        const auto& mat = engine->get_board().get_display_matrix();
        char sym = engine->get_current_player().get_symbol();

        if (!has_from) {
            if (mat[r][c] == sym) { has_from = true; from_r = r; from_c = c; return true; }
            return false;
        }
        if (r == from_r && c == from_c) return clear_sel(), true;
        if (mat[r][c] == sym) { from_r = r; from_c = c; return true; }

        bool ok = engine->submit_move(bgf::Move<char>(r, c, sym, from_r, from_c));
        clear_sel();
        return ok;
    }

    bool cell_clickable(int r, int c) const override {
        if (is_over() || !current_is_human()) return false;
        std::string sym(1, engine->get_current_player().get_symbol());
        if (cell_text(r, c) == sym) return true;
        return has_from && cell_text(r, c).empty();
    }

    std::vector<CellPos> selected_cells() const override {
        if (has_from && !is_over() && current_is_human()) return { CellPos{from_r, from_c} };
        return {};
    }

    bool step_ai() override { return clear_sel(), engine->step_ai(); }
    bool is_over() const override { return engine->get_status() != bgf::GameStatus::IN_PROGRESS; }
    bgf::GameStatus status() const override { return engine->get_status(); }

    std::string status_message() const override {
        if (has_from && !is_over() && current_is_human())
            return "Selected (" + std::to_string(from_r) + ", " + std::to_string(from_c) + ") -> pick destination";
        return engine->get_status_message();
    }

    int current_index() const override { return (&engine->get_current_player() == players[0].get()) ? 0 : 1; }
    std::string current_name() const override { return engine->get_current_player().get_name(); }
    bool current_is_human() const override { return engine->get_current_player().get_type() == bgf::PlayerType::HUMAN; }
    char player_symbol(int index) const override { return players[index]->get_symbol(); }

    int winner_index() const override {
        bgf::GameStatus s = engine->get_status();
        if (s == bgf::GameStatus::IN_PROGRESS || s == bgf::GameStatus::DRAW) return -1;
        int cur = current_index();
        return (s == bgf::GameStatus::WIN) ? cur : 1 - cur;
    }

    std::vector<CellPos> highlight() const override {
        bgf::GameStatus st = engine->get_status();
        if (st != bgf::GameStatus::WIN && st != bgf::GameStatus::LOSE) return {};
        return find_line3(engine->get_board().get_board_matrix(), engine->get_current_player().get_symbol());
    }
};

inline std::unique_ptr<GameSession> create_four_x_four(const PlayerSetup& a, const PlayerSetup& b) {
    auto make_player = [](const PlayerSetup& s, char sym) -> std::shared_ptr<bgf::Player<char>> {
        if (s.type == bgf::PlayerType::RANDOM) return std::make_shared<bgf::RandomPlayer<char>>(s.name, sym);
        if (s.type == bgf::PlayerType::AI)     return std::make_shared<fourxfour_ttt::FourAIPlayer>(s.name, sym);
        return std::make_shared<bgf::Player<char>>(s.name, sym, bgf::PlayerType::HUMAN);
    };

    char symA = a.symbol;
    char symB = (b.symbol == symA) ? ((symA == 'X') ? 'O' : 'X') : b.symbol;

    return std::make_unique<FourXFourSession>(
        std::make_shared<fourxfour_ttt::FourBoard>(),
        std::array<std::shared_ptr<bgf::Player<char>>, 2>{ make_player(a, symA), make_player(b, symB) }
    );
}