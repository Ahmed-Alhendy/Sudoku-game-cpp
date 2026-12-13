#pragma once
#include "Board.h"

class Validator
{
private:
public:
    Validator();
    ~Validator();
    bool isValidRow(const Board &board, int v, int r);
    bool isValidColumn(const Board &board, int v, int c);
    bool isValidBox(const Board &board, int v, int r, int c);
    bool isValidMove(const Board &board, int r, int c, int v);
};