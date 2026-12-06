#include "Numerical_UI.h"
#include <iostream>
#include <string>
#include <limits>

using namespace bgf;

namespace numerical_ttt {

    NumericalConsoleUI::NumericalConsoleUI() : ConsoleUI<int>() {}

    std::array<std::shared_ptr<Player<int>>, 2> NumericalConsoleUI::setup_players() {
        std::array<std::shared_ptr<Player<int>>, 2> players;
        for (int i = 0; i < 2; ++i) {
            std::string Label = (i == 0) ? "Player 1 (Odd Numbers)" : "Player 2(Even Numbers)";

            std::string name = prompt_player_name(Label);
           PlayerType type = prompt_player_type(Label);

            int symbol=i+1;
            if (type == PlayerType::HUMAN) {
                players[i] = std::make_shared<Player<int>>(name, symbol , PlayerType::HUMAN);
            } else if (type == PlayerType::RANDOM) {
                players[i] = std::make_shared<RandomPlayer<int>>(name, symbol);
            } else if (type == PlayerType::AI) {
                players[i] = std::make_shared<RandomPlayer<int>>(name, symbol);
            }
        }
        return players;
    }

    std::optional<Move<int>> NumericalConsoleUI::get_human_move(const Player<int>& player) {
        const Board<int>* board = player.get_board_ptr();
        bool is_odd_player = (player.get_symbol() == 1);

        if (board) {
            std::vector<bool> used_numbers(10, false);
            for (int i = 0; i < board->get_rows(); ++i) {
                for (int j = 0; j < board->get_columns(); ++j) {
                    int cell_value = board->get_cell(i, j);
                    if (cell_value != 0) {
                        used_numbers[cell_value] = true;
                    }
                }
            }

            int first_available_number = is_odd_player ? 1 : 2;
            std::cout << player.get_name() << " Available numbers: ";
            for (int n = first_available_number; n <= 9; n += 2) {
                if (!used_numbers[n]) {
                    std::cout << n<< " ";
                }
            }
            std::cout << "\n";
        }
        int x, y, number;
        std::cout << player.get_name() << "'s turn. Enter row, column, and number: ";
        if (!(std::cin >> x >> y >> number)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (!board || !board->in_bounds(x, y)) {
            std::cout << "Invalid move: Out of bounds.\n";
            return std::nullopt;
        }
        if (number < 1 || number > 9) {
            std::cout << "Invalid move: Number must be between 1 and 9.\n";
            return std::nullopt;
        }
        if (board->get_cell(x, y) != 0) {
            std::cout << "Invalid move: Cell is already taken.\n";
            return std::nullopt;
        }
        if ((number % 2 ==1 && player.get_symbol() != 1) || (number % 2 == 0 && player.get_symbol() != 2)) {
            std::cout << "Invalid move: You must use"<<(is_odd_player ? " odd" : " even")<<" numbers.\n";
            return std::nullopt;
        }
        return Move<int>(x, y, number);
    }

    /*void NumericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
        std::cout << "\n    0 1 2\n";
        int row_index = 0;
        for (const auto& row : matrix) {
            std::cout << row_index++ << " | ";
            for (const auto& cell : row) {
                if (cell == 0) {
                    std::cout << ". ";
                } else {
                    std::cout << cell << " ";
                }
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }*/
}