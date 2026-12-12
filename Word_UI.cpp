#include "Word_UI.h"
#include "Word_ttt.h"
#include "Word_AI.h"
#include <cctype>
#include <iostream>
#include <limits>
using namespace std;

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<WordSmartPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1", 'X'),
        create_player("Player 2", 'O')
    };
}

optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    cout << "\n" << player.get_name()
         << ", enter row, column (0 to 2) and a letter. Example: 1 2 A : ";

    int x, y;
    char letter;
    if (!(cin >> x >> y >> letter)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;          
    }

    if (x < 0 || x > 2 || y < 0 || y > 2) {
        display_message("Row and column must be between 0 and 2.");
        return nullopt;
    }
    if (!isalpha(static_cast<unsigned char>(letter))) {
        display_message("You must enter a letter (A-Z).");
        return nullopt;
    }

    return bgf::Move<char>(x, y, static_cast<char>(toupper(static_cast<unsigned char>(letter))));
}

void play_word() {
    if (!WordDictionary::load("dic.txt") && !WordDictionary::load("../dic.txt")) {
        cout << "\nCould not find dic.txt. Put dic.txt in the same folder you run the game from.\n";
        return;
    }

    auto ui = make_shared<WordConsoleUI>();
    auto board = make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}