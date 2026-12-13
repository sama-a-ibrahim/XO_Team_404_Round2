#pragma once
#include "Game_Session.h"
#include "Pyramid_ttt.h"
#include "Pyramid_ttt_AI.h"

#include <array>
#include <memory>
#include <string>

// The pyramid lives inside a 3x5 grid. This session tells the GUI to draw ONLY the 9 pyramid squares.
class PyramidSession : public CharSession {
public:
    using CharSession::CharSession;                     

    // the board keeps '.' for an empty pyramid square -> show it as an empty (clickable) cell
    std::string cell_text(int r, int c) const override {
        std::string t = CharSession::cell_text(r, c);
        return (t == ".") ? std::string() : t;
    }
    // cells outside the pyramid hold ' ' (the base class gives "" for them), pyramid squares give "." / "X" / "O"
    bool cell_visible(int r, int c) const override {
        return !CharSession::cell_text(r, c).empty();
    }
    bool cell_clickable(int r, int c) const override {
        return cell_visible(r, c) && GameSession::cell_clickable(r, c);
    }
};

inline std::unique_ptr<GameSession> create_pyramid(const PlayerSetup& a, const PlayerSetup& b) {

    auto make = [](const PlayerSetup& s, char sym) -> std::shared_ptr<bgf::Player<char>> {
        switch (s.type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(s.name, sym);
        case bgf::PlayerType::AI:
            return std::make_shared<pyramid_ttt::PyramidAIPlayer>(s.name, sym);
        default:
            return std::make_shared<bgf::Player<char>>(s.name, sym, bgf::PlayerType::HUMAN);
        }
    };
    char symA = a.symbol;
    char symB = (b.symbol == symA) ? (symA == 'X' ? 'O' : 'X') : b.symbol;

    return std::make_unique<PyramidSession>(
        std::make_shared<pyramid_ttt::PyramidBoard>(),
        std::array<std::shared_ptr<bgf::Player<char>>, 2>{ make(a, symA), make(b, symB) });
}
