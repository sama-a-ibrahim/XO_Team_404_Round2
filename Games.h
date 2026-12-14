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
};
inline const std::vector<GameInfo>& all_games() {
    static const std::vector<GameInfo> games = {
        { "Classic XO", "The legend that never gets old",
          "The OG. Three in a row wins, so claim the center and stay sharp!",
          Icon::Classic_XO, true, create_classic},

        { "SUS", "Spell it, score it",
          "Drop S and U letters and form S-U-S to grab points. Super sus!",
          Icon::SUS, true, create_sus },

        { "Four in a Row", "Drop it like it is hot",
          "Drop discs and connect four before your rival does.",
          Icon::FourInRow, true, create_four_in_a_row },
        
        { "5x5 Tic-Tac-Toe", "The big one",
          "A roomy 5x5 board. Plan ahead or get out-planned.",
          Icon::Grid5X5, true, create_five },
        
        { "Word Tic-Tac-Toe", "Letters on the loose",
          "Place letters and spell words to win. Bring your vocabulary!",
          Icon::Word, true, create_word, false,
          "Type a letter on your keyboard, then click a cell. First to spell a 3-letter word wins!" },
          
        { "Misere Tic-Tac-Toe", "Win by NOT winning",
          "Plot twist: make three in a row and you LOSE! Dodge the line, stay sneaky, and watch your rival fall for it.",
          Icon::Misere, true, create_misere },
        
        { "Diamond Tic-Tac-Toe", "Same game, shinier board",
          "A diamond-shaped board with fresh angles. Shine bright!",
          Icon::Diamond, true, create_diamond},

        { "4x4 Tic-Tac-Toe", "Bigger board, bigger plans",
          "More room, more moves, more trouble.",
          Icon::Grid4X4, true, create_four_x_four },

        { "Pyramid Tic-Tac-Toe", "Climb to the top",
          "A pyramid board. Build your way up and out-think your rival.",
          Icon::Pyramid, true, create_pyramid },

        { "Numerical Tic-Tac-Toe", "Numbers instead of X and O",
          "Math nerds, rise up! Play with numbers and chase the winning sum.",
          Icon::Numerical, true, create_numerical, false,
          "Player 1 plays odd numbers, Player 2 plays even. Make a line that adds up to 15!"
         },

        { "Infinity Tic-Tac-Toe", "The game that never ends",
          "Old marks fade as new ones land. Keep going, it is a loop!",
          Icon::Infinity, true, create_infinity },

        { "Memory Tic-Tac-Toe", "Trust your brain, not your eyes",
          "Your marks vanish after you place them. How good is your memory, really?",
          Icon::Memory, true, create_memory },
    };
    return games;
}