#include "Validator.h"
#include "Board.h"

Validator::Validator()
{
}

Validator::~Validator()
{
}

bool Validator::isValidRow(const Board &board, int v, int r)
{
    for (int c = 0; c < 9; c++)
    {
        if (v == board.getCellValue(r, c))
        {
            return false;
        }
    }
    return true;
}

bool Validator::isValidColumn(const Board &board, int v, int c)
{
    for (int r = 0; r < 9; r++)
    {
        if (v == board.getCellValue(r, c))
        {
            return false;
        }
    }
    return true;
}

bool Validator::isValidBox(const Board &board, int v, int r, int c)
{
    int startRow = (r / 3) * 3;
    int startCol = (c / 3) * 3;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board.getCellValue(i + startRow, j + startCol) == v)
            {
                return false;
            }
        }
    }
    return true;
}

bool Validator::isValidMove(const Board &board, int r, int c, int v)
{
    return isValidRow(board, v, r) && isValidColumn(board, v, c) && isValidBox(board, v, r, c);
}