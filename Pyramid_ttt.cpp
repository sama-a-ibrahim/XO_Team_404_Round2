#include "Pyramid_ttt.h"
#include "Pyramid_ttt_AI.h"
#include <cctype>
using namespace bgf;
namespace pyramid_ttt{
    PyramidBoard::PyramidBoard() : Board<char>(3, 5, Unused_Cell) {
        for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
         if (is_pyramid_square(i, j))
          board[i][j] = Empty_Cell;
    }

    bool PyramidBoard::is_pyramid_square(int x, int y) const {
        if (x == 0) return y == 2;                
        if (x == 1) return y >= 1 && y <= 3;        
        if (x == 2) return y >= 0 && y <= 4;      
        return false;                              
    }

    bool PyramidBoard::update_board(const Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        char s = move.get_symbol();

        if (!is_pyramid_square(x, y)) return false;   
        if (board[x][y] != Empty_Cell) return false;  
        if (s != 'X' && s != 'O') return false;       

        board[x][y] = s;
        ++n_moves;
        return true;
    }

    bool PyramidBoard::undo_move(const Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        if (!is_pyramid_square(x, y)) return false;
        if (board[x][y] != move.get_symbol()) return false;

        board[x][y] = Empty_Cell;
        --n_moves;
        return true;
    }

    std::unique_ptr<Board<char>> PyramidBoard::clone() const {
        return std::make_unique<PyramidBoard>(*this);
    }

    bool PyramidBoard::has_three(char s) const {
        const int dirs[4][2] = { {0,1}, {1,0}, {1,1}, {1,-1} };

        for (int i = 0; i < rows; ++i)                 
        for (int j = 0; j < columns; ++j)          
        for (const auto& d : dirs) {           
                    int count = 0;                     
                    for (int k = 0; k < 3; ++k) {      
                        int x = i + d[0] * k;
                        int y = j + d[1] * k;
                        if (in_bounds(x, y) && board[x][y] == s) ++count;
                    }
                    if (count == 3) return true;   
                }
        return false;
    }

    bool PyramidBoard::is_win(const Player<char>& player) const {
        return has_three(player.get_symbol());
    }

    bool PyramidBoard::is_draw(const Player<char>& player) const {
        return n_moves == Total_Squares && !is_win(player);   
    }

    std::vector<Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
        std::vector<Move<char>> moves;
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < columns; ++j)
                if (board[i][j] == Empty_Cell)             
                    moves.emplace_back(i, j, symbol);
        return moves;
    }


    PyramidUI::PyramidUI() : ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<Player<char>>, 2> PyramidUI::setup_players() {
        std::array<std::shared_ptr<Player<char>>, 2> players;
        char symbols[2];

        std::cout << "Player 1, choose your symbol (X or O): ";
        char choice;
        while (!(std::cin >> choice) ||
               (std::toupper(static_cast<unsigned char>(choice)) != 'X' &&
                std::toupper(static_cast<unsigned char>(choice)) != 'O')) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter X or O: ";
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        symbols[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(choice)));
        symbols[1] = (symbols[0] == 'X') ? 'O' : 'X';

        for (int i = 0; i < 2; ++i) {
            std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
            std::string name = prompt_player_name(label);
            PlayerType type = prompt_player_type(label);

            if (type == PlayerType::RANDOM)
                players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
            else if (type == PlayerType::AI)
                players[i] = std::make_shared<PyramidAIPlayer>(name, symbols[i]);
            else
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }

        display_message("\nThe pyramid squares are the dots:  row 0 -> column 2  |  row 1 -> columns 1 to 3  |  row 2 -> columns 0 to 4");
        return players;
    }

    std::optional<Move<char>> PyramidUI::get_human_move(const Player<char>& player) {
        std::cout << player.get_name() << " (" << player.get_symbol() << ")\n" << "Enter: row column : ";

        int x, y;
        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;                  
        }
        return Move<char>(x, y, player.get_symbol());
    }

}
