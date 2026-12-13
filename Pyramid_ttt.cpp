#include "Pyramid_ttt.h"
#include "Pyramid_ttt_AI.h"
#include <cctype>

using namespace bgf;

namespace pyramid_ttt {

    PyramidBoard::PyramidBoard() : Board<char>(3, 5, Unused_Cell) {
        // start with a 3x5 grid full of "unused", then open only the squares of the pyramid
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < columns; ++j)
                if (is_pyramid_square(i, j))
                    board[i][j] = Empty_Cell;
    }

    bool PyramidBoard::is_pyramid_square(int x, int y) const {
        if (x == 0) return y == 2;                  // top: only column 2
        if (x == 1) return y >= 1 && y <= 3;        // middle: columns 1, 2, 3
        if (x == 2) return y >= 0 && y <= 4;        // base: columns 0 to 4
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
             int count = 0;                     // how many of my symbol did I find?
             for (int k = 0; k < 3; ++k) {      // walk 3 cells: k = 0, 1, 2
                int x = i + d[0] * k;          // row of the k-th cell
                int y = j + d[1] * k;          // column of the k-th cell
                 if (in_bounds(x, y) && board[x][y] == s) ++count;
             }
                if (count == 3) return true;       // all 3 cells are mine
                }
        return false;
    }

    bool PyramidBoard::is_win(const Player<char>& player) const {
        return has_three(player.get_symbol());
    }

    bool PyramidBoard::is_draw(const Player<char>& player) const {
        return n_moves == Total_Squares && !is_win(player);   // all 9 squares are full and nobody won
    }

    std::vector<Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
        std::vector<Move<char>> moves;
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < columns; ++j)
                if (board[i][j] == Empty_Cell)             
                    moves.emplace_back(i, j, symbol);
        return moves;
    }

    // ============================== PyramidUI ==============================

    PyramidUI::PyramidUI() : ConsoleUI<char>(3) {}

    void PyramidUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
        if (matrix.empty() || matrix[0].empty()) return;

        const int margin = 4;                                 
        int rows = static_cast<int>(matrix.size());
        int cols = static_cast<int>(matrix[0].size());

        std::string header(margin + 4 * cols + 1, ' ');
        for (int j = 0; j < cols; ++j)
            header[margin + 4 * j + 2] = static_cast<char>('0' + j);
        std::cout << "\n" << header << "\n";

        std::string border;
        for (int i = 0; i < rows; ++i) {
            // first and last column of this row that really belong to the pyramid
            int first = -1, last = -1;
            for (int j = 0; j < cols; ++j)
                if (matrix[i][j] != ' ') {
                    if (first < 0) first = j;
                    last = j;
                }
            if (first < 0) continue;

            border = std::string(margin + 4 * first, ' ');
            for (int j = first; j <= last; ++j) border += "+---";
            border += "+";
            std::cout << border << "\n";

            std::string line(margin, ' ');
            line[margin - 2] = static_cast<char>('0' + i);      
            line += std::string(4 * first, ' ');
            for (int j = first; j <= last; ++j) {
                char ch = (matrix[i][j] == '.') ? ' ' : matrix[i][j];   
                line += "| ";
                line += ch;
                line += " ";
            }
            line += "|";
            std::cout << line << "\n";
        }
        std::cout << border << "\n" << std::endl;              
    }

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

        display_message("\nRow 0 has column 2  |  Row 1 has columns 1 to 3  |  Row 2 has columns 0 to 4");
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
