
#include <iostream>
#include <string>
#include <limits>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS_Game.h"
#include "FourInARow.h"
#include "Misere_ttt.h"
#include "Diamond_ttt.h"
#include "Numerical_ttt.h"
#include "Numerical_UI.h"
#include "Memory_ttt.h"
#include "Memory_ttt_UI.h"
#include "5x5_ttt.h"
#include "5x5_UI.h"
#include "Word_ttt.h"
#include "Word_UI.h"
#include"FourXFour_ttt.h"
#include"Pyramid_ttt.h"
#include "Infinity_ttt.h"   
#include "Infinity_ttt_UI.h"

using namespace std;

bool ask_play_again() {
    string response;
    while (true) {
        cout << "Do you want to play again? (yes/no): ";
        if (!getline(cin >> ws, response)) {
            cin.clear();
            continue;
        }
        size_t start = response.find_first_not_of(" \t\r\n");
        size_t end = response.find_last_not_of(" \t\r\n");
        response = (start == string::npos) ? "" : response.substr(start, end - start + 1);

        for (char& c : response)
            c = static_cast<char>(tolower(static_cast<unsigned char>(c)));

        if (response == "y" || response == "yes") return true;
        if (response == "n" || response == "no") return false;

        cout << "Invalid input. Please enter 'yes' or 'no'.\n";
    }
}
void play_XO() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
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

void play_four_in_a_row() {
    auto ui = make_shared<four_in_a_row::FourInARowConsoleUI>();
    auto board = make_shared<four_in_a_row::FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere_tic_tac_toe() {
    auto ui = std::make_shared<misere_ttt::MisereConsoleUI>();
    auto board = std::make_shared<misere_ttt::MisereBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    if (game.get_status() == bgf::GameStatus::LOSE) {
        ui->display_message("Player " + game.get_current_player().get_name() + " lost! Plot twist: making a line is a CRIME in this game!");
    } else if (game.get_status() == bgf::GameStatus::DRAW) {
        ui->display_message("Full board, clean hands. Both of you are too careful!");
    }
}
void play_diamond() {
    auto ui = std::make_shared<diamond_ttt::DiamondConsoleUI>();
    auto board = std::make_shared<diamond_ttt::DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    if (game.get_status() == bgf::GameStatus::WIN) {
        ui->display_message("Sparkling win! The diamond is yours.");
    } 
    else if (game.get_status() == bgf::GameStatus::DRAW) {
    ui->display_message("Nobody cracked the diamond this time. Rematch?");
    }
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


void play_five() {
    auto ui = std::make_shared<FiveConsoleUI>();
    auto board = std::make_shared<FiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_4x4() {
    auto ui = make_shared<fourxfour_ttt::FourUI>();
    auto board = make_shared<fourxfour_ttt::FourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = make_shared<pyramid_ttt::PyramidUI>();
    auto board = make_shared<pyramid_ttt::PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = make_shared<infinity_ttt::InfinityConsoleUI>();
    auto board = make_shared<infinity_ttt::InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


int main() {
    
    while (true) {
        cout << "\n********************************\n"
            << "Welcome to the Board Games Menu!\n"
            << "\n********************************\n"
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
            << "12. Classic XO\n"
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

            case 2:
                do {
                    play_four_in_a_row();
                }
                while (ask_play_again());
                break;

            case 3:
                do {
                    play_five();
                } 
                while (ask_play_again());
                break;

            case 4:
                do {
                    play_word();
                } 
                while (ask_play_again());
                break;

            case 5:
                do {
                    play_misere_tic_tac_toe();
                } 
                while (ask_play_again());
                break;

            case 6:
                do {
                    play_diamond();
                } while (ask_play_again());
                break;

            case 7:
                do{
                    play_4x4();
                }while (ask_play_again());
                break;
            
            case 8:
               do{
                play_pyramid();
            }while(ask_play_again());
            break;
                
            case 9:
                do {
                    play_numerical_tic_tac_toe();
                } 
                while (ask_play_again());
                break;
                
            case 10:
                do {
                    play_infinity();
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
            case 12:
                do {
                    play_XO();
                } 
                while (ask_play_again());
                break;
        }

    }
    return 0;
}