#pragma once
#include "Game_Session.h"
#include "Misere_GUI.h"
#include"FourXFour_GUI.h"
#include"Pyramid_ttt_GUI.h"
#include "FourInARow_GUI.h"
#include "SUS_GUI.h"
#include "Numerical_GUI.h"
#include "Memory_GUI.h"
#include "5x5_GUI.h"
#include "Word_GUI.h"
#include "Infinity_GUI.h"
#include"Diamond_GUI.h"
#include "XO_Game_GUI.h"
#include <functional>
#include <memory>
#include <string>
#include <vector>

enum class Icon { Classic_XO, SUS, FourInRow, Grid5X5, Word,  Misere, Diamond, Grid4X4, Pyramid, Numerical, Infinity, Memory};

using SessionFactory =
    std::function<std::unique_ptr<GameSession>(const PlayerSetup&, const PlayerSetup&)>;

struct GameInfo {
    std::string name;
    std::string tagline;
    std::string intro;
    Icon icon;
    bool has_ai;
    SessionFactory create;
    bool xo_symbols = true;        // false = اللعبة مش بتستخدم X/O
    std::string setup_hint;        // سطر شرح بيظهر في الإعداد وفي اللعب (اختياري)
    bool playable() const { return static_cast<bool>(create); }
    std::vector<std::string> how_to;     // لحد 3 خطوات قصيرة
};
inline const std::vector<GameInfo>& all_games() {
    static const std::vector<GameInfo> games = {
        { "Classic XO", "The legend that never gets old",
          "Claim the center and stay sharp!",
          Icon::Classic_XO, true, create_classic, true, "",
          { "Take turns placing X or O",
            "Get 3 in a row to win",
            "Board full with no line? It's a draw" } },

        { "SUS", "Spell it, score it",
          "Drop S and U letters and form S-U-S to grab points. Super sus!",
          Icon::SUS, true, create_sus, true, "",
          {"Take turns dropping an S or a U",
            "Make S-U-S in a line to score a point",
            "When the board is full, most points wins" } },

        { "Four in a Row", "Drop it like it is hot",
          "Drop discs and connect four before your rival does.",
          Icon::FourInRow, true, create_four_in_a_row, true, "",
          { "Take turns dropping a disc into a column",
            "Discs fall to the lowest free spot",
            "Connect 4 in a row, column or diagonal to win" }},
        
        { "5x5 Tic-Tac-Toe", "The big one",
          "Count your threes. Most lines wins!",
          Icon::Grid5X5, true, create_five, true, "",
          { "Take turns until only one square is empty",
            "Every 3 in a row (any direction) scores a point",
            "Most 3-in-a-rows after 24 moves wins" } },
        
        { "Word Tic-Tac-Toe", "Letters on the loose",
          "Place letters and spell words to win. Bring your vocabulary!",
          Icon::Word, true, create_word, false,
          "Type a letter on your keyboard, then click a cell. First to spell a 3-letter word wins!" ,
          { "Type a letter on your keyboard",
            "Click a cell to place it",
            "First valid 3-letter word in a line wins" } },
          
        { "Misere Tic-Tac-Toe", "Win by NOT winning",
          "Plot twist: make three in a row and you LOSE!",
          Icon::Misere, true, create_misere, true, "",
          { "Take turns placing X or O",
            "Make 3 in a row and you LOSE",
            "Force your rival to complete a line first" } },
        
        { "Diamond Tic-Tac-Toe", "Same game, shinier board",
          "Two lines, two directions. Shine bright!",
          Icon::Diamond, true, create_diamond, true, "",
          { "Take turns placing X or O on the diamond",
            "You need a line of 3 AND a line of 4",
            "The two lines must go in different directions" } },

        { "4x4 Tic-Tac-Toe", "Bigger board, bigger plans",
          "Slide your pieces and line up three!",
          Icon::Grid4X4, true, create_four_x_four, true, "",
          { "Each player starts with pieces on their own rows",
            "Each turn, slide one piece to an adjacent empty square",
            "Line up 3 in a row to win" } },

        { "Pyramid Tic-Tac-Toe", "Climb to the top",
          "A pyramid board. Build your way up and out-think your rival.",
          Icon::Pyramid, true, create_pyramid, true, "",
          { "Take turns placing X or O on the pyramid",
            "Line up 3 in a row to win",
            "Board full with no line? It's a draw" } },

        { "Numerical Tic-Tac-Toe", "Numbers instead of X and O",
          "Math nerds, rise up! Play with numbers and chase the winning sum.",
          Icon::Numerical, true, create_numerical, false,
          "Player 1 plays odd numbers, Player 2 plays even. Make a line that adds up to 15!",
          { "Player 1 uses odd numbers, Player 2 uses even",
            "Each number can only be used once",
            "First line of 3 that adds up to 15 wins" } },

        { "Infinity Tic-Tac-Toe", "The game that never ends",
          "Old marks fade as new ones land. Keep going, it is a loop!",
          Icon::Infinity, true, create_infinity, true, "",
          { "Take turns placing X or O",
            "Only your 3 newest marks stay, the oldest fades",
            "Line up 3 in a row to win" } },

        { "Memory Tic-Tac-Toe", "Trust your brain, not your eyes",
          "Your marks vanish. How good is your memory, really?",
          Icon::Memory, true, create_memory, true, "",
          { "Take turns placing X or O",
            "Marks are hidden right after you place them",
            "Remember where they are and make 3 in a row" } },
    };
    return games;
}