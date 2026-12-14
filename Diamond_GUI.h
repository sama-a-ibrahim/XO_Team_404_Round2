#pragma once
#include "Game_Session.h"
#include "Diamond_ttt.h"
#include "Diamond_ttt_AI.h"
#include <array>
#include <memory>

inline std::unique_ptr<GameSession> create_diamond(const PlayerSetup& a, const PlayerSetup& b) {
    auto make_player = [](const PlayerSetup& s, char sym) -> std::shared_ptr<bgf::Player<char>> {
        if (s.type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(s.name, sym);
        if (s.type == bgf::PlayerType::AI)
            return std::make_shared<diamond_ttt::DiamondMinimaxPlayer>(s.name, sym);
        return std::make_shared<bgf::Player<char>>(s.name, sym, bgf::PlayerType::HUMAN);
    };

    char symA = a.symbol;
    char symB = (b.symbol == symA) ? ((symA == 'X') ? 'O' : 'X') : b.symbol;

    return std::make_unique<CharSession>(
        std::make_shared<diamond_ttt::DiamondBoard>(),
        std::array<std::shared_ptr<bgf::Player<char>>, 2>{ make_player(a, symA), make_player(b, symB) },
        true
    );
}