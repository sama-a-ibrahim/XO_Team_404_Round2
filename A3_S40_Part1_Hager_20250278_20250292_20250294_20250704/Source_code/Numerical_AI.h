#pragma once

#include "BoardGame_Framework.h"
#include "Numerical_ttt.h"
#include "Numerical_UI.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

using namespace bgf;
namespace numerical_ttt {

    class NumericalAIPlayer : public Player<int> {
    private:
        std::mt19937 rng{ std::random_device{}() };
    public:
        NumericalAIPlayer(std::string name, int symbol);
        std::optional<Move<int>> choose_move() override;
    };

}