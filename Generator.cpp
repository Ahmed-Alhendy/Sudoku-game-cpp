#include "Generator.h"
#include <vector>
#include <algorithm>
#include <random>
#include <numeric>
using namespace std;

void Generator::fillBox(Board &board, int startRow, int startCol)
{
    vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    random_device rd;
    mt19937 gen(rd());
    shuffle(nums.begin(), nums.end(), gen);

    int idx = 0;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            board.setCellValue(startRow + i, startCol + j, nums[idx]);
            idx++;
        }
    }
}

void Generator::fillDiagonalBoxes(Board &board)
{
    for (int i = 0; i < 9; i += 3)
    {
        fillBox(board, i, i);
    }
}

// Removes a cell only if the puzzle still has exactly one solution
bool Generator::removeCells(Board &board, int emptyCellsCount)
{
    vector<int> positions(81);
    iota(positions.begin(), positions.end(), 0);
    random_device rd;
    mt19937 gen(rd());
    shuffle(positions.begin(), positions.end(), gen);

    int removed = 0;
    for (int pos : positions)
    {
        if (removed == emptyCellsCount)
        {
            break;
        }
        int r = pos / 9;
        int c = pos % 9;
        int backup = board.getCellValue(r, c);
        board.clearCell(r, c);

        if (solver.countSolutions(board) == 1)
        {
            removed++;
        }
        else
        {
            board.setCellValue(r, c, backup);
        }
    }
    return removed == emptyCellsCount;
}

void Generator::markFixedCells(Board &board)
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (!board.isCellEmpty(r, c))
            {
                board.forceSetCell(r, c, board.getCellValue(r, c), true);
            }
        }
    }
}

Generator::Generator()
{
}

Generator::~Generator()
{
}

void Generator::generate(Board &board, Board &solution, Difficulty difficulty)
{
    int minEmpty = 30;
    int maxEmpty = 35;

    switch (difficulty)
    {
    case Difficulty::EASY:
        minEmpty = 30;
        maxEmpty = 35;
        break;
    case Difficulty::MEDIUM:
        minEmpty = 36;
        maxEmpty = 43;
        break;
    case Difficulty::HARD:
        minEmpty = 44;
        maxEmpty = 50;
        break;
    case Difficulty::EXTREME:
        minEmpty = 51;
        maxEmpty = 56;
        break;
    }

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(minEmpty, maxEmpty);
    int emptyCount = dist(gen);

    // retry with a new grid if we can't remove enough cells
    do
    {
        board.reset();
        fillDiagonalBoxes(board);
        solver.Solve(board);
        solution = board; // save the full answer before removing cells
    } while (!removeCells(board, emptyCount));

    markFixedCells(board);
}
