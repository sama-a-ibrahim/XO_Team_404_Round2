#include "Infinity_ttt_UI.h"
#include "Infinity_ttt_AI.h"
#include <cctype>
#include <limits>

using namespace bgf;

namespace infinity_ttt{

    InfinityConsoleUI::InfinityConsoleUI() : ConsoleUI<char>(){}

     std::array<std::shared_ptr<Player<char>>, 2> InfinityConsoleUI::setup_players() {
        std::array<std::shared_ptr<Player<char>>, 2> players;

        char symbols[2] = {'X', 'O'};
        std::cout << "Player 1 please choose a symbol (X or O): ";
        char choice;
        while (!(std::cin >> choice) ||
         (std::toupper(static_cast<unsigned char>(choice)) != 'X' &&
          std::toupper(static_cast<unsigned char>(choice)) != 'O')) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Please choose (X or O): ";
        }
        symbols[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(choice)));
        symbols[1] = (symbols[0] == 'X') ? 'O' : 'X';

        for (int i =0; i < 2; ++i) {
            std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
            std::string name = prompt_player_name(label);
            PlayerType type = prompt_player_type(label);

            if (type == PlayerType::RANDOM)
                players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
            else if (type == PlayerType::AI)
                players[i] = std::make_shared<InfinityAIPlayer>(name, symbols[i]);
            else
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
        return players;
    }
    std::optional<Move<char>> InfinityConsoleUI::get_human_move(const Player<char>& player) {
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column: ";
        int x, y;
        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        const Board<char>* board = player.get_board_ptr();
        if (!board || !board->in_bounds(x, y)) {
            std::cout << "Invalid move: Out of bounds.\n";
            return std::nullopt;
        }
        return Move<char>(x, y, player.get_symbol());
        }
}