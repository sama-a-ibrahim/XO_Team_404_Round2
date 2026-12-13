#include "Misere_ttt.h"
#include "Misere_ttt_AI.h"
#include <iostream>
#include <string>
#include <limits>

namespace misere_ttt {
    MisereBoard::MisereBoard() : Board<char>(3, 3, BLANK) {}

    bool MisereBoard::has_line(char s) const{
        for (int i = 0 ; i < 3; i++){
            if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
            if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
        }
        return (board[0][0] == s && board[1][1] == s && board[2][2] == s ) || (board[0][2] == s && board[1][1] == s && board[2][0] == s);
    }
    bool MisereBoard::update_board(const Move<char>& move){
        int x = move.get_x();
        int y = move.get_y();
        if (!in_bounds(x,y) || board [x][y] != BLANK) return false;
        board[x][y] = move.get_symbol();
        n_moves++;
        return true;
    }
    bool MisereBoard::undo_move(const Move<char>& move){
        int x = move.get_x();
        int y = move.get_y();
        if (!in_bounds(x,y) || board [x][y] == BLANK) return false;
        board[x][y] = BLANK;
        n_moves--;
        return true;
    }
    bool MisereBoard::is_win (const Player<char>& player) const {
        return false;
    }
    bool MisereBoard::is_lose (const Player<char>& player) const {
        return has_line(player.get_symbol());
    }
    bool MisereBoard::is_draw (const Player<char>& player) const {
        return n_moves == 9 && !has_line(player.get_symbol());
    }
     std::unique_ptr<Board<char>> MisereBoard::clone() const {
        return std::make_unique<MisereBoard>(*this);
    }
    std::vector<Move<char>> MisereBoard::get_valid_moves(char symbol) const {
        std::vector<Move<char>> valid_moves;
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    valid_moves.emplace_back(i, j, symbol);
                }
            }
        }
        return valid_moves;
    }
    
    MisereConsoleUI::MisereConsoleUI() : ConsoleUI<char>() {}

    std::array<std::shared_ptr<Player<char>>, 2> MisereConsoleUI::setup_players() {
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
                players[i] = std::make_shared<MisereMinimaxPlayer>(name, symbols[i]);
            else
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
        return players;
    }
        std::optional<Move<char>> MisereConsoleUI::get_human_move(const Player<char>& player) {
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