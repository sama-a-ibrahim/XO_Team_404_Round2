#pragma once
#include "GUI_Players.h"
#include "Infinity_ttt.h"
#include "Infinity_ttt_AI.h"

inline std::unique_ptr<GameSession> create_infinity(const PlayerSetup& a, const PlayerSetup& b) {
    auto board = std::make_shared<infinity_ttt::InfinityBoard>();
    return std::make_unique<CharSession>(
        board,
        std::array<std::shared_ptr<bgf::Player<char>>, 2>{
            make_gui_player<infinity_ttt::InfinityAIPlayer>(a),
            make_gui_player<infinity_ttt::InfinityAIPlayer>(b) });
}