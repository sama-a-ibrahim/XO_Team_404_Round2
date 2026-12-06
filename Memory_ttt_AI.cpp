#include"Memory_ttt_AI.h"
using namespace bgf;

namespace {
    const int LINES[8][3][3] = {
        {{0,0} , {0,1} , {0,2}} , {{1,0} , {1,1} , {1,2}} , {{2,0} , {2,1} , {2,2}} ,
        {{0,0} , {1,0} , {2,0}} , {{0,1} , {1,1} , {2,1}} , {{0,2} , {1,2} , {2,2}} ,
        {{0,0} , {1,1} , {2,2}} , {{0,2} , {1,1} , {2,0}}
    };
}

MemoryAIPlayer::MemoryAIPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}
    std::optional<std::pair<int, int>> MemoryAIPlayer::find_completing_cell(
    char who, const std::vector<std::vector<char>>& m, const Grid& empty) const {
        for (const auto& line : LINES) {
              int mine = 0, empties = 0;
              std::pair<int, int> gap{ -1, -1 };

              for(const auto& cell : line) {
                int x = cell[0] , y = cell[1];
                if (empty[x][y]) {
                    ++empties; gap = {x , y} ;
                }
                else if (m [x][y]== who) {
                    ++mine ;
                }

              }
              if (mine == 2 && empties == 1) {
                return gap;
              }
        }
        return std:: nullopt;

    }
    std::optional<Move<char>> MemoryAIPlayer::choose_move() {
        const Board<char>* b = get_board_ptr();
        if (!b) return std::nullopt;

     std::vector<Move<char>> valid = b->get_valid_moves(symbol);
     if (valid.empty()) return std::nullopt;

     Grid empty{}; //the empty cells
    for (const auto& v : valid) empty[v.get_x()][v.get_y()] = true;

    const auto& m = b->get_board_matrix(); //the empty cells in the real board
    char apponent = (symbol == 'X') ? 'O' : 'X';

     if (auto cell = find_completing_cell(symbol, m, empty)) //win if i can
         return Move<char>(cell->first, cell->second, symbol);

    if (auto cell = find_completing_cell(apponent , m , empty)) //block for the apponent
         return Move<char>(cell->first, cell->second, symbol);

    if (empty[1][1]) return Move<char>(1, 1, symbol); //if the center cell is empty play it 

    std::vector<std::pair<int, int>> corners;
    for (auto c : { std::make_pair(0,0), std::make_pair(0,2), std::make_pair(2,0), std::make_pair(2,2) })
        if (empty[c.first][c.second]) corners.push_back(c);

        if (!corners.empty()) {
         auto c = corners[std::uniform_int_distribution<int>(0, (int)corners.size() - 1)(rng)];
         return Move<char>(c.first, c.second, symbol);
    }

      return valid [std::uniform_int_distribution<int>(0, (int)valid.size() - 1)(rng)];
}


    
         

    