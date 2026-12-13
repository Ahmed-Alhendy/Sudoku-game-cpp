#pragma once
#include "Cell.h"

class Board
{
private:
    Cell grid[9][9];

public:
    Board();
    ~Board();
    bool isValidBounds(int r, int c) const;
    int getCellValue(int r, int c) const;
    bool isCellFixed(int r, int c);
    bool isCellEmpty(int r, int c);
    bool setCellValue(int r, int c, int v);
    bool clearCell(int r, int c);
    void forceSetCell(int r, int c, int v, bool fixed);
    void reset();
    bool isFull();
};