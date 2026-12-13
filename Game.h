#pragma once
#include "Board.h"
#include "Generator.h"
#include "UI.h"
#include <vector>

class Game
{
private:
    Board board;
    Board solution;
    Generator generator;
    UI ui;
    int mistakes;
    bool isRunning;
    void startNewGame();
    void playLoop();
    bool processTurn(); // false = round is over
    bool readNumbers(std::vector<int> &numbers);
    void showSolution();
    void handleMove(int row, int col, int num);
    bool checkWin();

public:
    Game();
    ~Game();
    void run();
};