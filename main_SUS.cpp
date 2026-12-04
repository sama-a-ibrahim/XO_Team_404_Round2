#include "SUS_Game.h"
#include <iostream>
#include <limits>
#include <memory>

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

int main() {
    while (true) {
        std::cout << "\n=== Board Games Menu ===\n"
                  << "1. Exit\n"
                  << "2. SUS\n"
                  << "Choose an option: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        switch (choice) {
            case 1:
                return 0;
            case 2:
                play_sus();
                break;
            default:
                std::cout << "Invalid choice.\n";
                break;
        }
    }
}