#include "BoardGame_Framework.h"
#include "FourInARow.h"
#include <iostream>

int main() {
    auto ui = std::make_shared<four_in_a_row::FourInARowConsoleUI>();
    auto board = std::make_shared<four_in_a_row::FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    return 0;
}