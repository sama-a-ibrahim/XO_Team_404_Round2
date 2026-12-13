#pragma once
#include "GUI_Players.h"
#include "Memory_ttt.h"
#include "Memory_ttt_AI.h"

inline std::unique_ptr<GameSession> create_memory(const PlayerSetup& a, const PlayerSetup& b) {
    auto board = std::make_shared<MemoryBoard>();
    return std::make_unique<CharSession>(
        board,
        std::array<std::shared_ptr<bgf::Player<char>>, 2>{
            make_gui_player<MemoryAIPlayer>(a), make_gui_player<MemoryAIPlayer>(b) });
}
