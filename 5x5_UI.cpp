#include "5x5_UI.h"
#include "5x5_ttt.h"
#include "5x5_AI.h"
#include <iostream>
#include <limits>
using namespace std;

FiveConsoleUI::FiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> FiveConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<FiveSmartPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> FiveConsoleUI::get_human_move(const bgf::Player<char>& player) {

    const FiveBoard* fb = dynamic_cast<const FiveBoard*>(player.get_board_ptr());
    if (fb) {
        cout << "\nScore -> X: " << fb->count_threes('X')
             << " | O: " << fb->count_threes('O')
             << " | Moves played: " << fb->get_n_moves() << "/24\n";
    }

    cout << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0 to 4): ";

    int x, y;
    if (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;         
    }

    if (x < 0 || x > 4 || y < 0 || y > 4) {
        display_message("Row and column must be between 0 and 4.");
        return nullopt;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
