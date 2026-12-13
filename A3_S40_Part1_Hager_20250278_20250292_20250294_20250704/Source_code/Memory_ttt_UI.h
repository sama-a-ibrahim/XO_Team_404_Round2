#pragma once
#include"BoardGame_Framework.h"
#include<memory>
#include<array>
#include<optional>

class MemoryConsoleUI : public bgf:: ConsoleUI<char> {
    public:
     MemoryConsoleUI();
     
     std::array<std::shared_ptr< bgf:: Player<char> >, 2 > setup_players() override;
      // an array has the type of player , pointer on the player and delete the player as soon as we done

      std::optional<bgf::Move<char>> get_human_move(const bgf:: Player<char>& Player) override;
      //read a player (const) doesnt modify it return move or nullopt

};
