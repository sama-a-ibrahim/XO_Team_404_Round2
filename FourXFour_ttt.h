#pragma once
#include"BoardGame_Framework.h"
#include<array>
#include<string>
#include<optional>
#include<vector>
#include<memory>
namespace fourxfour_ttt {
    class FourBoard : public bgf :: Board<char> {
        private:
        static constexpr char Empty_Cell = ' ';
        bool has_three(char s) const;

        public:

    FourBoard();
    bool update_board(const bgf::Move<char>& move) override; //take moves return true if this move applied false if not
    bool is_win(const bgf:: Player<char>& player) const override;
    bool is_draw(const bgf:: Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; //take symbol XO and return all the moves the symbol can do

    bool undo_move(const bgf::Move<char>& move) override; //ai try the moves
    std::unique_ptr<bgf::Board<char>> clone() const override; //AI try on another version of the board so the original board stay the same
      };

      class FourUI : public bgf::ConsoleUI<char> {
        public:
        FourUI();
        std::array<std::shared_ptr<bgf::Player<char> > , 2> setup_players() override;
        std::optional<bgf:: Move<char>> get_human_move(const bgf:: Player<char>& Player) override;
      };
 }
