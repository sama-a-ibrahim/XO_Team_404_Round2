#include <iostream>
#include <string>
#include <limits>

#include "BoardGame_Framework.h"
#include "SUS_Game.h"
#include "Numerical_ttt.h"
#include "Numerical_UI.h"
#include "Memory_ttt.h"
#include "Memory_ttt_UI.h"


using namespace std;

bool ask_play_again() {
    char response;
    while (true) {
        cout << "Do you want to play again? (yes/no): ";
        if (!(cin >> response)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter 'yes' or 'no'.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');   
        response = static_cast<char>(tolower(static_cast<unsigned char>(response)));
        if (response == 'y') {
            return true;
        } else if (response == 'n') {
            return false;
        } else {
            cout << "Invalid input. Please enter 'yes' or 'no'.\n";
        }
    }
}

void play_sus() {
    auto ui = std::make_shared<sus::SUSConsoleUI>();
    auto board = std::make_shared<sus::SUSBoard>();
    auto players = ui->setup_players();
    ui->configure_board(*board);

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    ui->display_message("Final Score -> Player 1 (" + std::string(1, board->get_p1_letter()) +
                        "): " + std::to_string(board->get_p1_score()) +
                        " | Player 2 (" + std::string(1, board->get_p2_letter()) +
                        "): " + std::to_string(board->get_p2_score()));
}

void play_numerical_tic_tac_toe() {
    auto ui = std::make_shared<numerical_ttt::NumericalConsoleUI>();
    auto board = std::make_shared<numerical_ttt::NumericalBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


int main() {
    
    while (true) {
        cout << "\n*************************\n"
            << "Welcome to the Board Games Menu!\n"
            << "\n*************************\n"
            << "1. SUS\n"
            << "2. Four in a Row\n"
            << "3. 5x5 Tic-Tac-Toe\n"
            << "4. Word Tic-Tac-Toe\n"
            << "5. Misere Tic-Tac-Toe\n"
            << "6. Diamond Tic-Tac-Toe\n"
            << "7. 4x4 Tic-Tac-Toe\n"
            << "8. Pyramid Tic-Tac-Toe\n"
            << "9. Numerical Tic-Tac-Toe\n"
            << "10. Infinity Tic-Tac-Toe\n"
            << "11. Memory Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(cin >> choice)) {
           cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
            continue;
        }
        if (choice == 0) {
            cout << "Exiting the program. Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1:
                do {
                    play_sus();
                } 
                while (ask_play_again());
                break;
            case 9:
                do {
                    play_numerical_tic_tac_toe();
                } 
                    while (ask_play_again());
                break;

            case 11:
                do {
                    play_memory();
                }
                while (ask_play_again());
                break;
            default:
                cout << "Invalid choice.\n";
                break;
        }
    }
    return 0;
}