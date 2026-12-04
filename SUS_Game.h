#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sus {

    class SUSBoard : public bgf::Board<char> {
    private:
        static constexpr char BLANK = ' ';
        int p1_score = 0;
        int p2_score = 0;
        char p1_letter = 'S';
        char p2_letter = 'U';
        std::array<int, 8> line_owner{ 0, 0, 0, 0, 0, 0, 0, 0 };
        std::array<std::array<int, 8>, 10> owner_history{};

        static char normalize_letter(char c);
        char expected_letter_for_move_number(int move_num) const;
        void recompute_scores(int scorer_id);

        static constexpr std::array<std::array<std::pair<int, int>, 3>, 8> LINES{{
            {{{0, 0}, {0, 1}, {0, 2}}},
            {{{1, 0}, {1, 1}, {1, 2}}},
            {{{2, 0}, {2, 1}, {2, 2}}},
            {{{0, 0}, {1, 0}, {2, 0}}},
            {{{0, 1}, {1, 1}, {2, 1}}},
            {{{0, 2}, {1, 2}, {2, 2}}},
            {{{0, 0}, {1, 1}, {2, 2}}},
            {{{0, 2}, {1, 1}, {2, 0}}}
        }};

    public:
        SUSBoard(char first_letter = 'S', char second_letter = 'U');

        bool set_player_letters(char first_letter, char second_letter);
        char get_p1_letter() const;
        char get_p2_letter() const;
        int get_p1_score() const;
        int get_p2_score() const;
        int get_score_for_symbol(char player_symbol) const;

        bool update_board(const bgf::Move<char>& move) override;
        bool undo_move(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_lose(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
    };

    class SUSFixedPlayer : public bgf::Player<char> {
    private:
        char fixed_letter;

    public:
        SUSFixedPlayer(std::string name, char symbol, bgf::PlayerType type, char letter);
        char get_fixed_letter() const;
        std::optional<bgf::Move<char>> choose_move() override;
    };

    class SUSAIPlayer : public bgf::Player<char> {
    private:
        char p1_letter;
        char p2_letter;

        char letter_for_next_move(int next_move_num) const;
        int evaluate(const SUSBoard& b) const;
        int minimax(SUSBoard& b, int depth, bool maximizing, int alpha, int beta) const;

    public:
        SUSAIPlayer(std::string name, char symbol, char first_letter, char second_letter);
        std::optional<bgf::Move<char>> choose_move() override;
    };

    class SUSConsoleUI : public bgf::ConsoleUI<char> {
    private:
        char p1_letter = 'S';
        char p2_letter = 'U';

        char prompt_first_player_letter();

    public:
        SUSConsoleUI();

        char get_p1_letter() const;
        char get_p2_letter() const;
        void configure_board(SUSBoard& board) const;

        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };

}