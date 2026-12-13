#include "Board.h"
#include "Cell.h"

Board::Board()
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            grid[r][c].setPoint(r, c);
        }
    }
}

Board::~Board()
{
}

bool Board::isValidBounds(int r, int c) const
{
    if (r >= 0 && r < 9 && c >= 0 && c < 9)
    {
        return true;
    }
    return false;
}

int Board::getCellValue(int r, int c) const
{
    if (isValidBounds(r, c))
    {
        return grid[r][c].getValue();
    }
    return -1;
}

bool Board::isCellFixed(int r, int c)
{
    return isValidBounds(r, c) && grid[r][c].getIsFixed();
}

bool Board::isCellEmpty(int r, int c)
{
    return isValidBounds(r, c) && grid[r][c].IsEmpty();
}

bool Board::setCellValue(int r, int c, int v)
{
    if (isValidBounds(r, c))
    {
        return grid[r][c].setValue(v);
    }
    return false;
}

bool Board::clearCell(int r, int c)
{
    if (isValidBounds(r, c))
    {
        return grid[r][c].Clear();
    }
    return false;
}

void Board::forceSetCell(int r, int c, int v, bool fixed)
{
    if (isValidBounds(r, c))
    {
        grid[r][c].forceSet(v, fixed);
    }
}

void Board::reset()
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            grid[r][c].forceSet(0, false);
        }
    }
}

bool Board::isFull()
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (grid[r][c].IsEmpty())
            {
                return false;
            }
        }
    }
    return true;
}