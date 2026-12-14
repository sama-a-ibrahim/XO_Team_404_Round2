#pragma once
#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct PlayerSetup {
    std::string name;
    bgf::PlayerType type = bgf::PlayerType::HUMAN;
    char symbol = 'X';
};

using CellPos = std::pair<int, int>; 

class GameSession {
public:
    virtual ~GameSession() = default;

    virtual int rows() const = 0;
    virtual int cols() const = 0;
    virtual std::string cell_text(int r, int c) const = 0;
    virtual bool human_click(int r, int c) = 0;
    virtual bool step_ai() = 0;
    virtual bool is_over() const = 0;
    virtual bgf::GameStatus status() const = 0;
    virtual std::string status_message() const = 0;
    virtual int current_index() const = 0; 
    virtual std::string current_name() const = 0;
    virtual bool current_is_human() const = 0;
    virtual char player_symbol(int index) const = 0;
    virtual int winner_index() const = 0; 
    virtual std::vector<CellPos> highlight() const { return {}; }
    virtual std::vector<std::vector<CellPos>> highlights() const {
        auto h = highlight();
        if (h.size() >= 2)
            return { h };
        return {};
    }

    virtual std::vector<int> pool_numbers(int player) const { return {}; }
    virtual bool number_used(int n) const { return false; }
    virtual int  pending_number() const { return 0; }
    virtual bool set_number(int n) { return false; }

    
    virtual char picked_letter() const { return 0; }  
    virtual bool cell_visible(int r, int c) const { (void)r; (void)c; return true; }
    virtual bool cell_clickable(int r, int c) const { return cell_text(r, c).empty(); }
    virtual std::vector<CellPos> selected_cells() const { return {}; }
    virtual bool key_char(char c) { (void)c; return false; } 
    virtual int cell_owner(int r, int c) const { return -1; }
    
};
class CharSession : public GameSession {
    std::shared_ptr<bgf::Board<char>> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::unique_ptr<bgf::GameEngine<char>> engine;
    bool diamond_rule = false;

    static std::vector<CellPos> find_line3(const std::vector<std::vector<char>>& m, char s) {
        const int R = static_cast<int>(m.size());
        const int C = R ? static_cast<int>(m[0].size()) : 0;
        const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c)
                for (auto& d : dirs) {
                    std::vector<CellPos> line;
                    for (int k = 0; k < 3; ++k) {
                        int rr = r + d[0] * k, cc = c + d[1] * k;
                        if (rr < 0 || rr >= R || cc < 0 || cc >= C || m[rr][cc] != s) break;
                        line.emplace_back(rr, cc);
                    }
                    if (line.size() == 3) return line;
                }
        return {};
    }
public:
    CharSession(std::shared_ptr<bgf::Board<char>> b, std::array<std::shared_ptr<bgf::Player<char>>, 2> p,bool diamond = false)
        : board(std::move(b)), players(std::move(p)),
        engine(std::make_unique<bgf::GameEngine<char>>(board, players, nullptr)),
        diamond_rule(diamond) {}

    int rows() const override { return engine->get_board().get_rows(); }
    int cols() const override { return engine->get_board().get_columns(); }

    std::string cell_text(int r, int c) const override {
        char ch = engine->get_board().get_display_matrix()[r][c];
        return ch == ' ' ? std::string() : std::string(1, ch);
    }
    bool human_click(int r, int c) override {
        if (is_over() || !current_is_human()) return false;
        char sym = engine->get_current_player().get_symbol();
        return engine->submit_move(bgf::Move<char>(r, c, sym));
    }
    bool step_ai() override { return engine->step_ai(); }

    bool is_over() const override { return engine->get_status() != bgf::GameStatus::IN_PROGRESS; }
    bgf::GameStatus status() const override { return engine->get_status(); }
    std::string status_message() const override { return engine->get_status_message(); }

    int current_index() const override {
        return (&engine->get_current_player() == players[0].get()) ? 0 : 1;
    }
    std::string current_name() const override { return engine->get_current_player().get_name(); }
    bool current_is_human() const override {
        return engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }
    char player_symbol(int index) const override { return players[index]->get_symbol(); }

    int winner_index() const override {
        bgf::GameStatus s = engine->get_status();
        if (s == bgf::GameStatus::IN_PROGRESS || s == bgf::GameStatus::DRAW) return -1;
        int cur = current_index();
        return (s == bgf::GameStatus::WIN) ? cur : 1 - cur;
    }
    std::vector<CellPos> highlight() const override {
        bgf::GameStatus s = engine->get_status();
        if (s != bgf::GameStatus::WIN && s != bgf::GameStatus::LOSE) return {};
        return find_line3(engine->get_board().get_display_matrix(), engine->get_current_player().get_symbol());
    }

    std::vector<std::vector<CellPos>> highlights() const override {
        bgf::GameStatus st = engine->get_status();
        if (st != bgf::GameStatus::WIN && st != bgf::GameStatus::LOSE) return {};
        if (!diamond_rule) {                       // باقي الألعاب: الخط القديم
            auto h = highlight();
            if (h.size() >= 2) return { h };
            return {};
        }
        const auto m = engine->get_board().get_display_matrix();
        char s = engine->get_current_player().get_symbol();
        const int R = (int)m.size(), C = R ? (int)m[0].size() : 0;
        const int dirs[4][2] = { {1,0}, {0,1}, {1,1}, {1,-1} };

        // أطول خط متصل لكل اتجاه
        std::vector<CellPos> best[4];
        for (int d = 0; d < 4; ++d)
            for (int r = 0; r < R; ++r)
                for (int c = 0; c < C; ++c) {
                    int pr = r - dirs[d][0], pc = c - dirs[d][1];
                    if (pr >= 0 && pr < R && pc >= 0 && pc < C && m[pr][pc] == s) continue;
                    std::vector<CellPos> line;
                    int rr = r, cc = c;
                    while (rr >= 0 && rr < R && cc >= 0 && cc < C && m[rr][cc] == s) {
                        line.emplace_back(rr, cc); rr += dirs[d][0]; cc += dirs[d][1];
                    }
                    if (line.size() > best[d].size()) best[d] = line;
                }

        // نختار اتجاه فيه خط 3+ واتجاه مختلف فيه خط 4+
        for (int i = 0; i < 4; ++i) {
            if (best[i].size() < 3) continue;
            for (int j = 0; j < 4; ++j) {
                if (i == j || best[j].size() < 4) continue;
                return { best[i], best[j] };
            }
        }
        return {};
    }
};