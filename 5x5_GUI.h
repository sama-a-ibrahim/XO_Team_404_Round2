#pragma once
#include "GUI_Players.h"
#include "5x5_ttt.h"     
#include "5x5_AI.h"       
#include <set>
#include <string>

class FiveSession : public CharSession {
    std::shared_ptr<FiveBoard> fb;

public:
    FiveSession(std::shared_ptr<FiveBoard> b, std::array<std::shared_ptr<bgf::Player<char>>, 2> p)
        : CharSession(b, std::move(p)), fb(std::move(b)) {}

    std::string current_name() const override {
        return CharSession::current_name() + "  (X:" + std::to_string(fb->count_threes('X')) +
               "  O:" + std::to_string(fb->count_threes('O')) + ")";
    }

    std::string status_message() const override {
        std::string m = CharSession::status_message();
        if (!m.empty())
            m += "  (X: " + std::to_string(fb->count_threes('X')) + " pts - O: " +
                 std::to_string(fb->count_threes('O')) + " pts)";
        return m;
    }

    std::vector<CellPos> highlight() const override {
        if (!is_over()) return {};
        int w = winner_index();
        if (w < 0) return {};
        std::string s(1, player_symbol(w));
        const int R = rows(), C = cols();
        const int dr[4] = { 0, 1, 1, 1 }, dc[4] = { 1, 0, 1, -1 };
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c)
                for (int d = 0; d < 4; ++d) {
                    int r2 = r + 2 * dr[d], c2 = c + 2 * dc[d];
                    if (r2 < 0 || r2 >= R || c2 < 0 || c2 >= C) continue;
                    if (cell_text(r, c) == s && cell_text(r + dr[d], c + dc[d]) == s && cell_text(r2, c2) == s)
                        return { {r, c}, {r + dr[d], c + dc[d]}, {r2, c2} };
                }
        return {};
    }
};

inline std::unique_ptr<GameSession> create_five(const PlayerSetup& a, const PlayerSetup& b) {
    auto board = std::make_shared<FiveBoard>();
    return std::make_unique<FiveSession>(
        board,
        std::array<std::shared_ptr<bgf::Player<char>>, 2>{
            make_gui_player<FiveSmartPlayer>(a), make_gui_player<FiveSmartPlayer>(b) });
}
