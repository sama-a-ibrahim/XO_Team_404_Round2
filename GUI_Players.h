#pragma once
#include "Game_Session.h"
#include <memory>

template <class AIPlayer>
std::shared_ptr<bgf::Player<char>> make_gui_player(const PlayerSetup& s) {
    switch (s.type) {
    case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<char>>(s.name, s.symbol);
    case bgf::PlayerType::AI:
        return std::make_shared<AIPlayer>(s.name, s.symbol);
    default:
        return std::make_shared<bgf::Player<char>>(s.name, s.symbol, bgf::PlayerType::HUMAN);
    }
}