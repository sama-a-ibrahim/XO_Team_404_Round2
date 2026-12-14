#pragma once
#include "Game_Session.h"
#include "XO_Game.h"

#include <array>
#include <memory>

inline std::unique_ptr<GameSession> create_classic(const PlayerSetup& a, const PlayerSetup& b) {
    auto make = [](const PlayerSetup& s, char sym) -> std::shared_ptr<bgf::Player<char>> {
        switch (s.type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(s.name, sym);
        case bgf::PlayerType::AI:
            return std::make_shared<XOMinimaxPlayer>(s.name, sym);
        default:
            return std::make_shared<bgf::Player<char>>(s.name, sym, bgf::PlayerType::HUMAN);
        }
    };
    char symA = a.symbol;
    char symB = (b.symbol == symA) ? (symA == 'X' ? 'O' : 'X') : b.symbol;

    return std::make_unique<CharSession>(
        std::make_shared<XOBoard>(),
        std::array<std::shared_ptr<bgf::Player<char>>, 2>{ make(a, symA), make(b, symB) });
}