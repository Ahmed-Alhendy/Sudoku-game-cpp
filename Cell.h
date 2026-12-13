#pragma once

// هنا بتعمل include للكلاسات أو المكتبات اللي الهيدر محتاجها بس
// مثال: #include "Board.h"
// مثال: #include <vector>

class Cell {
private:

    int value;
    bool isFixed;
    int row;
    int column;

public:

    Cell(int v ,bool isfixed ,int r ,int c);
    Cell();
    ~Cell();
    bool setValue (int v);
    int getValue() const;
    bool getIsFixed();
    bool IsEmpty();
    int getRow();
    int getColumn();
    void setPoint(int r ,int c);
    bool Clear();
    void forceSet(int v, bool fixed);

};