#include "Diamond_ttt.h"

namespace diamond_ttt{
    DiamondBoard::DiamondBoard() : Board<char>(SIZE, SIZE, BLANK) {}

    bool DiamondBoard::is_valid_move(int x , int y)const{
        return in_bounds(x,y);
    }
    bool DiamondBoard::update_board(const Move<char>& move){
        int x = move.get_x();
        int y = move.get_y();
        if (!is_valid_move(x,y) || board[x][y] != BLANK) return false;
        board[x][y] = move.get_symbol();
        n_moves++;
        return true;
    }
    int DiamondBoard::line_length(char s, int x, int y, int dx, int dy) const{
        if (!in_bounds(x,y) || board[x][y] != s) return 0;

        int count = 1;
        for (int k = 1; in_bounds(x + k * dx, y + k * dy) && board[x + k * dx][y + k * dy] == s; k++){
            count++;
        }
        for (int k = 1; in_bounds(x - k * dx, y - k * dy) && board[x - k * dx][y - k * dy] == s; k++){
            count++;
        }
        return count;
    }
    bool DiamondBoard::has_line_of_length(char s, int dx, int dy, int min_len) const{
        for (int i = 0; i < rows; i++){
            for (int j = 0; j < columns; j++){
                if (line_length(s, i, j, dx, dy) >= min_len){
                    return true;
                }
            }
        }
        return false;
    }
    bool DiamondBoard::is_win(const Player<char>& player) const{
        char s = player.get_symbol();
        const int directions[4][2] = {{1, 0}, {0, 1}, {1, 1}, {1, -1}};

        for (int i = 0; i < 4; i++){
            if (!has_line_of_length(s, directions[i][0], directions[i][1], 3)) continue;
            for (int j = 0; j < 4; j++){
                if (i == j) continue;
                if (has_line_of_length(s, directions[j][0], directions[j][1], 4)) return true;
            }
        }
        return false;
    }
    bool DiamondBoard::is_draw(const Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
    }
    bool DiamondBoard::undo_move(const Move<char>& move){
        int x = move.get_x();
        int y = move.get_y();
        if (!is_valid_move(x,y) || board[x][y] == BLANK) return false;
        board[x][y] = BLANK;
        n_moves--;
        return true;
    }
    std::vector<Move<char>> DiamondBoard::get_valid_moves(char symbol)const {
        std::vector<Move<char>> valid_moves;
        for (int i = 0; i < rows ; i++){
            for (int j = 0; j < columns ; j++){
                if (is_valid_move(i,j) && board[i][j] == BLANK){
                    valid_moves.emplace_back(i,j,symbol);
                }
            }
        }
        return valid_moves;
    }
    std::unique_ptr<Board<char>> DiamondBoard::clone() const {
        return std::make_unique<DiamondBoard>(*this);
    }


    DiamondConsoleUI::DiamondConsoleUI() : ConsoleUI<char>(5) {}

    std::array<std::shared_ptr<Player<char>>, 2> DiamondConsoleUI::setup_players() {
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
                players[i] = std::make_shared<DiamondMinimaxPlayer>(name, symbols[i]);
            else
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
        return players;
    }
    std::optional<Move<char>> DiamondConsoleUI::get_human_move(const Player<char>& player){
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column 0 ---> 4): ";
        int x, y;
        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter two integers for row and column.\n";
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
    void DiamondConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
        const int n = static_cast<int>(matrix.size());
        const int half = 3;
        const int width = (2 * (n - 1) + 1) * half + 3;

        std::cout << "\n";
        for (int r = 0; r <= 2 * (n - 1); ++r) {
            std::string line(width, ' ');
            for (int i = 0; i < n; ++i) {
                int j = r - i;
                if (j < 0 || j >= n) continue;

                std::string cell;
                if (matrix[i][j] == ' '){
                    cell = "[" + std::to_string(i) + "," + std::to_string(j) + "]";
                }
                else{
                    cell = std::string("[ ") + matrix[i][j] + " ]";
                }
                int pos = (j - i + (n - 1)) * half;
                line.replace(pos, cell.size(), cell);
            }
            std::cout << line << "\n";
        }
        std::cout << std::endl;
    }
}