#pragma once
#include"BoardGame_Framework.h"
#include<memory>
#include<array>
#include<optional>

class MemoryConsoleUI : public bgf:: ConsoleUI<char> {
    public:
     MemoryConsoleUI();
     
     std::array<std::shared_ptr< bgf:: Player<char> >, 2 > setup_players() override;

      std::optional<bgf::Move<char>> get_human_move(const bgf:: Player<char>& Player) override;

};
