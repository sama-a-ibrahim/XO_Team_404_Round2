#pragma once
#include "BoardGame_Framework.h"
#include <memory>
#include <vector>
#include <optional>
#include <array>

using namespace bgf;

namespace misere_ttt {

    class MisereBoard : public Board<char> {
    private:
        static constexpr char BLANK = ' ';
        bool has_line(char s) const;

    public:
        MisereBoard();

        bool update_board(const Move<char>& move) override;
        bool undo_move(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_lose(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;

        std::unique_ptr<Board<char>> clone() const override;
        std::vector<Move<char>> get_valid_moves(char symbol) const override;
    };

    class MisereConsoleUI : public ConsoleUI<char> {
    public:
        MisereConsoleUI();

        std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
        std::optional<Move<char>> get_human_move(const Player<char>& player) override;
    };
}