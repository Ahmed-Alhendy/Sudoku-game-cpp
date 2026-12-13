#pragma once
#include "Board.h"
#include "Solver.h"

enum class Difficulty
{
    EASY,
    MEDIUM,
    HARD,
    EXTREME
};

class Generator
{
    Solver solver;

    void fillBox(Board &board, int startRow, int startCol);
    void fillDiagonalBoxes(Board &board);
    bool removeCells(Board &board, int emptyCellsCount);
    void markFixedCells(Board &board);

public:
    Generator();
    ~Generator();

    void generate(Board &board, Board &solution, Difficulty difficulty);
};