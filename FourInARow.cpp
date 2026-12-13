#include "FourInARow.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <algorithm>
#include <cctype>
#include <string>

namespace four_in_a_row {


    FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, BLANK) {}

    int FourInARowBoard::lowest_free_row(int col) const {
        for (int r = rows - 1; r >= 0; --r) {
            if (board[r][col] == BLANK) return r;
        }
        return -1;
    }

    int FourInARowBoard::top_piece_row(int col) const {
        for (int r = 0; r < rows; ++r) {
            if (board[r][col] != BLANK) return r;
        }
        return -1;
    }

    bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
        int col = move.get_y();
        if (col < 0 || col >= columns) return false;

        int row = lowest_free_row(col);
        if (row == -1) return false;   

        board[row][col] = move.get_symbol();
        ++n_moves;
        return true;
    }

    bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
        int col = move.get_y();
        if (col < 0 || col >= columns) return false;

        int row = top_piece_row(col);
        if (row == -1) return false;

        board[row][col] = BLANK;
        --n_moves;
        return true;
    }

    bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
        char s = player.get_symbol();
        static const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                for (const auto& d : dirs) {
                    bool four = true;
                    for (int k = 0; k < 4; ++k) {
                        int rr = r + d[0] * k;
                        int cc = c + d[1] * k;
                        if (!in_bounds(rr, cc) || board[rr][cc] != s) {
                            four = false;
                            break;
                        }
                    }
                    if (four) return true;
                }
            }
        }
        return false;
    }

    bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
        return n_moves == rows * columns && !is_win(player);
    }

    std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        for (int c = 0; c < columns; ++c) {
            int r = lowest_free_row(c);
            if (r != -1) moves.emplace_back(r, c, symbol);
        }
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
        return std::make_unique<FourInARowBoard>(*this);
    }


    FourInARowMinimaxPlayer::FourInARowMinimaxPlayer(std::string name, char symbol, int depth)
        : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI), max_depth(depth) {
    }

    char FourInARowMinimaxPlayer::opponent_symbol() const {
        return (symbol == 'X') ? 'O' : 'X';
    }

    
    int FourInARowMinimaxPlayer::score_window(int mine, int theirs) const {
        if (mine > 0 && theirs > 0) return 0;   
        if (mine == 3) return 50;
        if (mine == 2) return 10;
        if (theirs == 3) return -60;            
        if (theirs == 2) return -10;
        return 0;
    }

    
    int FourInARowMinimaxPlayer::evaluate(const bgf::Board<char>& b) const {
        const int rows = b.get_rows();
        const int cols = b.get_columns();
        const char opp = opponent_symbol();
        int score = 0;

        
        const int center = cols / 2;
        for (int r = 0; r < rows; ++r) {
            char ch = b.get_cell(r, center);
            if (ch == symbol) score += 3;
            else if (ch == opp) score -= 3;
        }

        static const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                for (const auto& d : dirs) {
                    bool inside = true;
                    int mine = 0, theirs = 0;
                    for (int k = 0; k < 4; ++k) {
                        int rr = r + d[0] * k;
                        int cc = c + d[1] * k;
                        if (!b.in_bounds(rr, cc)) { inside = false; break; }
                        char ch = b.get_cell(rr, cc);
                        if (ch == symbol) ++mine;
                        else if (ch == opp) ++theirs;
                    }
                    if (inside) score += score_window(mine, theirs);
                }
            }
        }
        return score;
    }


    int FourInARowMinimaxPlayer::minimax(bgf::Board<char>& b, int depth, int alpha, int beta, bool maximizing) const {
        bgf::Player<char> me(name, symbol, bgf::PlayerType::AI);
        bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

        
        if (b.is_win(me))  return WIN_SCORE + depth;
        if (b.is_win(opp)) return -WIN_SCORE - depth;
        if (b.is_draw(me)) return 0;
        if (depth == 0)    return evaluate(b);

        char turn = maximizing ? symbol : opponent_symbol();
        std::vector<bgf::Move<char>> moves = b.get_valid_moves(turn);
        if (moves.empty()) return 0;

        
        const int center = b.get_columns() / 2;
        std::sort(moves.begin(), moves.end(),
            [center](const bgf::Move<char>& a, const bgf::Move<char>& c) {
                return std::abs(a.get_y() - center) < std::abs(c.get_y() - center);
            });

        if (maximizing) {
            int best = std::numeric_limits<int>::min();
            for (const auto& m : moves) {
                b.update_board(m);
                best = std::max(best, minimax(b, depth - 1, alpha, beta, false));
                b.undo_move(m);
                alpha = std::max(alpha, best);
                if (alpha >= beta) break;  
            }
            return best;
        }
        else {
            int best = std::numeric_limits<int>::max();
            for (const auto& m : moves) {
                b.update_board(m);
                best = std::min(best, minimax(b, depth - 1, alpha, beta, true));
                b.undo_move(m);
                beta = std::min(beta, best);
                if (alpha >= beta) break;   
            }
            return best;
        }
    }

    std::optional<bgf::Move<char>> FourInARowMinimaxPlayer::choose_move() {
        const bgf::Board<char>* board = get_board_ptr();
        if (!board) return std::nullopt;

        std::unique_ptr<bgf::Board<char>> sim = board->clone();
        if (!sim) return std::nullopt;

        std::vector<bgf::Move<char>> candidates = sim->get_valid_moves(symbol);
        if (candidates.empty()) return std::nullopt;

        const int center = sim->get_columns() / 2;
        std::sort(candidates.begin(), candidates.end(),
            [center](const bgf::Move<char>& a, const bgf::Move<char>& c) {
                return std::abs(a.get_y() - center) < std::abs(c.get_y() - center);
            });

        int best_score = std::numeric_limits<int>::min();
        std::optional<bgf::Move<char>> best_move = std::nullopt;

        for (const auto& m : candidates) {
            sim->update_board(m);
            int score = minimax(*sim, max_depth - 1,
                std::numeric_limits<int>::min(),
                std::numeric_limits<int>::max(), false);
            sim->undo_move(m);

            if (score > best_score) {
                best_score = score;
                best_move = m;
            }
        }
        return best_move;
    }
    
     

    FourInARowConsoleUI::FourInARowConsoleUI() : bgf::ConsoleUI<char>(3) {}

        std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {

        char my_symbol = ' ';
        std::cout << "Do you want to play as X or O? (X plays first): ";
        while (true) {
            char c;
            if (!(std::cin >> c)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input. Enter X or O: ";
                continue;
            }
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            if (c == 'X' || c == 'O') { my_symbol = c; break; }
            std::cout << "Invalid choice. Enter X or O: ";
        }
        const char opp_symbol = (my_symbol == 'X') ? 'O' : 'X';

        std::cout << "\nChoose your opponent:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n"
                  << "3. Smart AI\n> ";
        int choice = 0;
        while (!(std::cin >> choice) || choice < 1 || choice > 3) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1, 2, or 3: ";
        }

        std::string my_name = prompt_player_name("your");

        std::shared_ptr<bgf::Player<char>> me =
            std::make_shared<bgf::Player<char>>(my_name, my_symbol, bgf::PlayerType::HUMAN);

        std::shared_ptr<bgf::Player<char>> opponent;
        if (choice == 1) {
            std::string opp_name = prompt_player_name(std::string("Player ") + opp_symbol);
            opponent = std::make_shared<bgf::Player<char>>(opp_name, opp_symbol, bgf::PlayerType::HUMAN);
        }
        else if (choice == 2) {
            opponent = std::make_shared<bgf::RandomPlayer<char>>("Computer", opp_symbol);
        }
        else {
            opponent = std::make_shared<FourInARowMinimaxPlayer>("Smart AI", opp_symbol);
        }

        if (my_symbol == 'X') return { me, opponent };
        return { opponent, me };
    }

    std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int col;
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
            << "), choose a column (0 to 6): ";

        while (!(std::cin >> col) || col < 0 || col > 6) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number between 0 and 6: ";
        }

        return bgf::Move<char>(0, col, player.get_symbol());
    }

}