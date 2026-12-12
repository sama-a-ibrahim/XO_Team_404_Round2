#pragma once
#include"FourXFour_ttt.h"
#include"FourXFour_ttt_AI.h"
#include<cctype>
#include <cstdlib>
using namespace bgf;
namespace fourxfour_ttt {
    FourBoard::FourBoard() : Board<char>(4, 4, Empty_Cell) {
        const char top[4] = {'O' , 'X' , 'O' , 'X'};
        const char bottom[4] = {'X' , 'O' , 'X' , 'O'};
        for(int j =0 ; j<4 ; ++j) {
            board[0][j] = top[j];
            board[3][j] = bottom[j];
        }

    }
    bool FourBoard :: update_board(const Move<char>& move) {
        if(!move.has_origin()) return false;
        int x = move.get_x() , y = move.get_y() ; //destination
        int fx = *move.get_from_x() , fy = *move.get_from_y() ; //from where
        char s = move.get_symbol() ; //my symbol
        if(!in_bounds(x , y) || !in_bounds(fx , fy)) return false;
        if(board[fx][fy] != s) return false;
        if(board[x][y] != Empty_Cell) return false;
        if (std::abs(x - fx) + std::abs(y - fy) != 1) return false;

        board[fx][fy] = Empty_Cell;
        board[x][y] = s;
        ++n_moves;
        return true;
    }
    bool FourBoard:: undo_move(const Move<char>& move) {
        if (!move.has_origin()) return false;
        int x = move.get_x(), y = move.get_y();
        int fx = *move.get_from_x(), fy = *move.get_from_y();
        char s = move.get_symbol();

        if (board[x][y] != s) return false; //for AI to try
        board[x][y] = Empty_Cell;
        board[fx][fy] = s;
        --n_moves;
        return true;
    }
    std::unique_ptr<Board<char>> FourBoard::clone() const {
        return std::make_unique<FourBoard>(*this);
    }
    bool FourBoard::has_three(char s) const {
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
                if (count == 3)  return true;      
                }
                 return false;
            }

     bool FourBoard::is_win(const Player<char>& player) const {
                return has_three(player.get_symbol());
     }
     bool FourBoard::is_draw(const Player<char>& player) const{
        if(is_win(player)) return false;
        char next = (player.get_symbol() == 'X') ? 'O' : 'X';
        return get_valid_moves(next).empty();
     }
     std:: vector<Move<char>> FourBoard:: get_valid_moves(char symbol) const{
        std::vector<Move<char>> moves;
        const int dirs [4][2] = { {-1 , 0} , {1 , 0} , {0 , -1} , {0 , 1} };
        for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != symbol) continue;               
             for (const auto& d : dirs) {
                int x = i + d[0], y = j + d[1];
                if (in_bounds(x, y) && board[x][y] == Empty_Cell)
                moves.emplace_back(x, y, symbol, i, j);   
                }
            }
        return moves;
     }


//==================================FOURUI==========================================//

FourUI::FourUI() : ConsoleUI<char>(3) {}
std:: array<std:: shared_ptr<Player<char>>, 2> FourUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
        char symbols[2];

        std::cout << "Player 1, choose your symbol (X or O): ";
        char choice;
        while (!(std::cin >> choice) ||
               (std::toupper(static_cast<unsigned char>(choice)) != 'X' &&
                std::toupper(static_cast<unsigned char>(choice)) != 'O')){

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
                players[i] = std::make_shared<FourAIPlayer>(name, symbols[i]);
            else
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
        return players;
    }

    std::optional<Move<char>> FourUI::get_human_move(const Player<char>& player) {
        std::cout << player.get_name() << " (" << player.get_symbol() << ")\n"
                  << "Enter: from_row from_col to_row to_col : ";

        int fx, fy, tx, ty;
        if (!(std::cin >> fx >> fy >> tx >> ty)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;                 
        }
        return Move<char>(tx, ty, player.get_symbol(), fx, fy);
}
}

    


