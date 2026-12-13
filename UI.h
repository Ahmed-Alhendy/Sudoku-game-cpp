#pragma once
#include <string>
#include "Board.h"

class UI
{
private:

public:
    UI();
    ~UI();

    void displayMenu();
    void displayBoard(Board &board, int mistakes);
    void displayMessage(const std::string &message);
    void displayWin();
    void displayGameOver();
};