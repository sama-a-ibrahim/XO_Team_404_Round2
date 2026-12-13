#include "SUS_Game.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <random>

namespace sus {

    constexpr std::array<std::array<std::pair<int, int>, 3>, 8> SUSBoard::LINES;

    char SUSBoard::normalize_letter(char c) {
        char up = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        return (up == 'S' || up == 'U') ? up : '\0';
    }

    char SUSBoard::expected_letter_for_move_number(int move_num) const {
        return (move_num % 2 == 1) ? p1_letter : p2_letter;
    }

    void SUSBoard::recompute_scores(int scorer_id) {
        int new_p1 = 0;
        int new_p2 = 0;

        for (int idx = 0; idx < 8; ++idx) {
            const auto& ln = LINES[idx];
            char a = board[ln[0].first][ln[0].second];
            char b = board[ln[1].first][ln[1].second];
            char c = board[ln[2].first][ln[2].second];

            bool is_sus = (a == 'S' && b == 'U' && c == 'S');
            if (is_sus) {
                if (line_owner[idx] == 0) {
                    line_owner[idx] = scorer_id;
                }
                if (line_owner[idx] == 1) {
                    ++new_p1;
                } else if (line_owner[idx] == 2) {
                    ++new_p2;
                }
            } else {
                line_owner[idx] = 0;
            }
        }

        p1_score = new_p1;
        p2_score = new_p2;
    }

    SUSBoard::SUSBoard(char first_letter, char second_letter)
        : bgf::Board<char>(3, 3, BLANK) {
        for (auto& snap : owner_history) {
            snap.fill(0);
        }
        set_player_letters(first_letter, second_letter);
        owner_history[0] = line_owner;
    }

    bool SUSBoard::set_player_letters(char first_letter, char second_letter) {
        if (n_moves > 0) return false;

        char f = normalize_letter(first_letter);
        char s = normalize_letter(second_letter);
        if (f == '\0') f = 'S';
        if (s == '\0' || s == f) s = (f == 'S') ? 'U' : 'S';

        p1_letter = f;
        p2_letter = s;
        p1_score = 0;
        p2_score = 0;
        line_owner.fill(0);
        for (auto& snap : owner_history) {
            snap.fill(0);
        }
        owner_history[0] = line_owner;
        return true;
    }

    char SUSBoard::get_p1_letter() const {
        return p1_letter;
    }

    char SUSBoard::get_p2_letter() const {
        return p2_letter;
    }

    int SUSBoard::get_p1_score() const {
        return p1_score;
    }

    int SUSBoard::get_p2_score() const {
        return p2_score;
    }

    int SUSBoard::get_score_for_symbol(char player_symbol) const {
        return (player_symbol == '1') ? p1_score : p2_score;
    }

    bool SUSBoard::update_board(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        char letter = normalize_letter(move.get_symbol());

        if (!in_bounds(x, y)) return false;
        if (board[x][y] != BLANK) return false;
        if (letter == '\0') return false;

        int next_move_num = n_moves + 1;
        if (next_move_num >= static_cast<int>(owner_history.size())) return false;

        char expected = expected_letter_for_move_number(next_move_num);
        if (letter != expected) return false;

        board[x][y] = letter;
        n_moves = next_move_num;

        int scorer_id = (n_moves % 2 == 1) ? 1 : 2;
        recompute_scores(scorer_id);
        owner_history[n_moves] = line_owner;
        return true;
    }

    bool SUSBoard::undo_move(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        if (n_moves <= 0) return false;
        if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

        board[x][y] = BLANK;
        --n_moves;
        line_owner = owner_history[n_moves];
        recompute_scores(0);
        return true;
    }

    bool SUSBoard::is_win(const bgf::Player<char>& player) const {
        if (n_moves < rows * columns) return false;
        int my_score = get_score_for_symbol(player.get_symbol());
        int opp_score = (player.get_symbol() == '1') ? p2_score : p1_score;
        return my_score > opp_score;
    }

    bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
        if (n_moves < rows * columns) return false;
        int my_score = get_score_for_symbol(player.get_symbol());
        int opp_score = (player.get_symbol() == '1') ? p2_score : p1_score;
        return my_score < opp_score;
    }

    bool SUSBoard::is_draw(const bgf::Player<char>&) const {
        return (n_moves == rows * columns) && (p1_score == p2_score);
    }

    std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
        if (n_moves >= rows * columns) return {};

        int next_move_num = n_moves + 1;
        char expected_letter = expected_letter_for_move_number(next_move_num);

        if (symbol == '1' && (next_move_num % 2 != 1)) return {};
        if (symbol == '2' && (next_move_num % 2 != 0)) return {};

        char norm = normalize_letter(symbol);
        if (norm != '\0' && norm != expected_letter) return {};

        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    moves.emplace_back(i, j, expected_letter);
                }
            }
        }
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
        auto copy = std::make_unique<SUSBoard>(this->p1_letter, this->p2_letter);
        copy->board = this->board;
        copy->n_moves = this->n_moves;
        copy->p1_score = this->p1_score;
        copy->p2_score = this->p2_score;
        copy->line_owner = this->line_owner;
        copy->owner_history = this->owner_history;
        return copy;
    }

    SUSFixedPlayer::SUSFixedPlayer(std::string name, char symbol, bgf::PlayerType type, char letter)
        : bgf::Player<char>(std::move(name), symbol, type),
          fixed_letter(static_cast<char>(std::toupper(static_cast<unsigned char>(letter)))) {}

    char SUSFixedPlayer::get_fixed_letter() const {
        return fixed_letter;
    }

    std::optional<bgf::Move<char>> SUSFixedPlayer::choose_move() {
        if (this->type != bgf::PlayerType::RANDOM) return std::nullopt;
        const bgf::Board<char>* b = this->get_board_ptr();
        if (!b) return std::nullopt;

        std::vector<bgf::Move<char>> moves = b->get_valid_moves(this->symbol);
        if (moves.empty()) {
            moves = b->get_valid_moves(fixed_letter);
        }
        if (moves.empty()) return std::nullopt;

        static std::mt19937 rng{ std::random_device{}() };
        std::uniform_int_distribution<int> dist(0, static_cast<int>(moves.size()) - 1);
        return moves[dist(rng)];
    }

    SUSAIPlayer::SUSAIPlayer(std::string name, char symbol, char first_letter, char second_letter)
        : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
          p1_letter(static_cast<char>(std::toupper(static_cast<unsigned char>(first_letter)))),
          p2_letter(static_cast<char>(std::toupper(static_cast<unsigned char>(second_letter)))) {}

    char SUSAIPlayer::letter_for_next_move(int next_move_num) const {
        return (next_move_num % 2 == 1) ? p1_letter : p2_letter;
    }

    int SUSAIPlayer::evaluate(const SUSBoard& b) const {
        int my = b.get_score_for_symbol(this->symbol);
        int opp = (this->symbol == '1') ? b.get_p2_score() : b.get_p1_score();
        return my - opp;
    }

    int SUSAIPlayer::minimax(SUSBoard& b, int depth, bool maximizing, int alpha, int beta) const {
        if (b.get_n_moves() == b.get_rows() * b.get_columns() || depth == 0) {
            return evaluate(b) * 100;
        }

        char ch = letter_for_next_move(b.get_n_moves() + 1);

        if (maximizing) {
            int best = std::numeric_limits<int>::min();
            for (int r = 0; r < b.get_rows(); ++r) {
                for (int c = 0; c < b.get_columns(); ++c) {
                    if (b.get_cell(r, c) != ' ') continue;
                    bgf::Move<char> m(r, c, ch);
                    if (!b.update_board(m)) continue;
                    int score = minimax(b, depth - 1, false, alpha, beta);
                    b.undo_move(m);
                    best = std::max(best, score);
                    alpha = std::max(alpha, best);
                    if (beta <= alpha) return best;
                }
            }
            return (best == std::numeric_limits<int>::min()) ? evaluate(b) * 100 : best;
        } else {
            int best = std::numeric_limits<int>::max();
            for (int r = 0; r < b.get_rows(); ++r) {
                for (int c = 0; c < b.get_columns(); ++c) {
                    if (b.get_cell(r, c) != ' ') continue;
                    bgf::Move<char> m(r, c, ch);
                    if (!b.update_board(m)) continue;
                    int score = minimax(b, depth - 1, true, alpha, beta);
                    b.undo_move(m);
                    best = std::min(best, score);
                    beta = std::min(beta, best);
                    if (beta <= alpha) return best;
                }
            }
            return (best == std::numeric_limits<int>::max()) ? evaluate(b) * 100 : best;
        }
    }

    std::optional<bgf::Move<char>> SUSAIPlayer::choose_move() {
        const auto* base_ptr = this->get_board_ptr();
        const auto* sus_ptr = dynamic_cast<const SUSBoard*>(base_ptr);
        if (!sus_ptr) return std::nullopt;

        auto cloned_base = sus_ptr->clone();
        auto* sim = dynamic_cast<SUSBoard*>(cloned_base.get());
        if (!sim) return std::nullopt;

        char ch = letter_for_next_move(sim->get_n_moves() + 1);
        int best_val = std::numeric_limits<int>::min();
        std::optional<bgf::Move<char>> best_move;

        for (int r = 0; r < sim->get_rows(); ++r) {
            for (int c = 0; c < sim->get_columns(); ++c) {
                if (sim->get_cell(r, c) != ' ') continue;
                bgf::Move<char> candidate(r, c, ch);
                if (!sim->update_board(candidate)) continue;
                int val = minimax(*sim, 6, false,
                                    std::numeric_limits<int>::min(),
                                    std::numeric_limits<int>::max());
                sim->undo_move(candidate);
                if (val > best_val) {
                    best_val = val;
                    best_move = candidate;
                }
            }
        }

        return best_move;
    }

    char SUSConsoleUI::prompt_first_player_letter() {
        char letter = ' ';
        std::cout << "Choose your letter (S or U): ";
        while (!(std::cin >> letter) ||
               (std::toupper(static_cast<unsigned char>(letter)) != 'S' &&
                std::toupper(static_cast<unsigned char>(letter)) != 'U')) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter S or U: ";
        }
        return static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    }

    SUSConsoleUI::SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}

    char SUSConsoleUI::get_p1_letter() const {
        return p1_letter;
    }

    char SUSConsoleUI::get_p2_letter() const {
        return p2_letter;
    }

    void SUSConsoleUI::configure_board(SUSBoard& board) const {
        board.set_player_letters(p1_letter, p2_letter);
    }

    void SUSConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
        bgf::ConsoleUI<char>::display_board_matrix(matrix);
    }

        std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
        
        p1_letter = prompt_first_player_letter();
        p2_letter = (p1_letter == 'S') ? 'U' : 'S';

        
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
            std::make_shared<SUSFixedPlayer>(my_name, '1', bgf::PlayerType::HUMAN, p1_letter);

        std::shared_ptr<bgf::Player<char>> opponent;
        if (choice == 1) {
            std::string opp_name = prompt_player_name("Player 2");
            opponent = std::make_shared<SUSFixedPlayer>(opp_name, '2', bgf::PlayerType::HUMAN, p2_letter);
        }
        else if (choice == 2) {
            opponent = std::make_shared<SUSFixedPlayer>("Computer", '2', bgf::PlayerType::RANDOM, p2_letter);
        }
        else {
            opponent = std::make_shared<SUSAIPlayer>("Smart AI", '2', p1_letter, p2_letter);
        }

        std::cout << "You are Player 1 with letter '" << p1_letter
                  << "' and you play first. Your opponent uses '" << p2_letter << "'.\n";

        return { me, opponent };
    }

    std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
        if (const auto* sus_b = dynamic_cast<const SUSBoard*>(player.get_board_ptr())) {
            std::cout << "Scores -> Player 1 (" << sus_b->get_p1_letter() << "): " << sus_b->get_p1_score()
                      << " | Player 2 (" << sus_b->get_p2_letter() << "): " << sus_b->get_p2_score() << "\n";
        }

        char fixed_ch = (player.get_symbol() == '1') ? p1_letter : p2_letter;
        if (const auto* fp = dynamic_cast<const SUSFixedPlayer*>(&player)) {
            fixed_ch = fp->get_fixed_letter();
        }

        int r = -1, c = -1;
        std::cout << player.get_name() << " (Player " << player.get_symbol()
                  << ", letter '" << fixed_ch << "') - Enter row (0-2) and col (0-2): ";
        if (!(std::cin >> r >> c)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        return bgf::Move<char>(r, c, fixed_ch);
    }

}