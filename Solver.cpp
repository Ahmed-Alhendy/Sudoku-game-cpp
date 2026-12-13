#include "Solver.h"

Solver::Solver()
{
}

Solver::~Solver()
{
}

bool Solver::Solve(Board &board)
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (board.isCellEmpty(r, c))
            {
                for (int i = 1; i < 10; i++)
                {
                    if (validator.isValidMove(board, r, c, i))
                    {
                        board.setCellValue(r, c, i);
                        if (Solve(board))
                        {
                            return true;
                        }
                        board.clearCell(r, c);
                    }
                }
                return false;
            }
        }
    }
    return true;
}

// Counts solutions (stops at limit). Picks the cell with the fewest candidates first to stay fast.
int Solver::countSolutions(Board &board, int limit)
{
    int bestR = -1, bestC = -1, bestCount = 10;
    int best[9];

    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (!board.isCellEmpty(r, c))
            {
                continue;
            }
            int options[9];
            int n = 0;
            for (int v = 1; v <= 9; v++)
            {
                if (validator.isValidMove(board, r, c, v))
                {
                    options[n++] = v;
                }
            }
            if (n < bestCount)
            {
                bestR = r;
                bestC = c;
                bestCount = n;
                for (int i = 0; i < n; i++)
                {
                    best[i] = options[i];
                }
            }
        }
    }

    if (bestR == -1)
    {
        return 1; // board is full
    }

    int total = 0;
    for (int i = 0; i < bestCount && total < limit; i++)
    {
        board.setCellValue(bestR, bestC, best[i]);
        total += countSolutions(board, limit - total);
        board.clearCell(bestR, bestC);
    }
    return total;
}
