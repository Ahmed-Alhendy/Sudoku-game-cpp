#pragma once
#include "Validator.h"
#include "Board.h"

class Solver
{
private:
    Validator validator;

public:
    Solver();
    ~Solver();
    bool Solve(Board &board);
    int countSolutions(Board &board, int limit = 2);
};