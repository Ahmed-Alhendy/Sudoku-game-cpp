
#include "Cell.h"

Cell::Cell()
{
    value = 0;
    isFixed = false;
    row = 0;
    column = 0;
}

Cell::~Cell()
{
}

bool Cell::setValue(int v)
{
    if (!isFixed && 9 >= v && v >= 1)
    {
        value = v;
        return true;
    }
    else
    {
        return false;
    }
}

int Cell::getValue() const
{
    return value;
}

bool Cell::getIsFixed()
{
    return isFixed;
}

bool Cell::IsEmpty()
{
    if (value == 0)
    {
        return true;
    }
    return false;
}

int Cell::getRow()
{
    return row;
}

int Cell::getColumn()
{
    return column;
}

void Cell::setPoint(int r, int c)
{
    row = r;
    column = c;
}

bool Cell::Clear()
{
    if (!isFixed)
    {
        value = 0;
        return true;
    }
    else
    {
        return false;
    }
}

void Cell::forceSet(int v, bool fixed)
{
    value = v;
    isFixed = fixed;
}
