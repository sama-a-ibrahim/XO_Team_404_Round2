#include"Memory_ttt_UI.h"
#include"Memory_ttt_AI.h"
#include<cctype>
using namespace bgf;

MemoryConsoleUI :: MemoryConsoleUI() : ConsoleUI<char> (5) {} //cell width
std::array<std::shared_ptr<Player<char>>, 2> MemoryConsoleUI::setup_players() {
    std:: array<std::shared_ptr<Player<char>> , 2> players ; //players array اللي هنعملها return

     char symbols[2]; //symbol for each player
     std:: cout<< "Player 1 please choose a symbol (X or O): ";
     char choice;
     while (!(std::cin>> choice)|| (std:: toupper(static_cast<unsigned char>(choice)) != 'X' &&
      std:: toupper(static_cast<unsigned char>(choice)) != 'O')) {
        std:: cin.clear();
        std:: cin.ignore(std:: numeric_limits<std:: streamsize> :: max() , '\n');
        std:: cout<< "Invalid choice please choose (X or O) : ";
      }

      symbols[0] = static_cast<char> (std::toupper( static_cast<unsigned char>(choice) ));
      symbols[1] = (symbols[0] == 'X') ? 'O' : 'X';



    for(int i=0 ; i<2 ; ++i) // loop once i=0 for the first player, i=1 for the 2nd player
    {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")"; //if i=0 then player1 (x)and change it to string
        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label); //function from consoleUI print the menu 1-human 2-random 3-AI and return what the user choose

        if (type == PlayerType::RANDOM)
        players[i] = std:: make_shared<RandomPlayer<char>> (name , symbols[i]);
        else if(type == PlayerType::AI)
        players[i] = std::make_shared<MemoryAIPlayer> (name , symbols[i]);
        else
        players[i] = std::make_shared<Player<char>> (name , symbols[i] , PlayerType::HUMAN);   
    }
    return players;
}
//gethumanmove a function called from gameengine if its a human turn
std::optional<Move<char>> MemoryConsoleUI:: get_human_move(const Player<char>& Player)  {
    std::cout << Player.get_name() << " (" << Player.get_symbol() << "), enter row and column: " ;
    int x, y; //the rows and column numbers chosen if the user enter letters insted of no then its wrong and we modify what he did
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
}

const Board<char>* board = Player.get_board_ptr(); //make sure that the board is not empty and the no the user enters is in the board limits
if (board && !board->in_bounds(x, y)) {
    display_message("Row and column must be between 0 and 2.");
    return std::nullopt;
}
return Move<char>(x, y, Player.get_symbol());

 }


