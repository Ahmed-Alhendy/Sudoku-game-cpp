#include <iostream>
#include <sstream>
#include <string>
#include "Game.h"
#include "Generator.h"
#include "Board.h"
using namespace std;

void Game::startNewGame()
{
    ui.displayMenu();
    vector<int> input;
    while (true)
    {
        if (!readNumbers(input))
        {
            isRunning = false;
            return;
        }
        if (input.size() == 1 && input[0] >= 0 && input[0] <= 4)
        {
            break;
        }
        ui.displayMessage("Invalid choice! Enter a number from 0 to 4:");
    }
    int diff = input[0];
    Difficulty selectedDiff = Difficulty::EASY;
    switch (diff)
    {
    case 0:
        isRunning = false;
        return;
    case 1:
        selectedDiff = Difficulty::EASY;
        break;
    case 2:
        selectedDiff = Difficulty::MEDIUM;
        break;
    case 3:
        selectedDiff = Difficulty::HARD;
        break;
    case 4:
        selectedDiff = Difficulty::EXTREME;
        break;
    }
    mistakes = 0;
    generator.generate(board, solution, selectedDiff);
}

void Game::playLoop()
{
    while (isRunning)
    {
        ui.displayBoard(board, mistakes);
        if (!processTurn())
        {
            break;
        }
        if (checkWin())
        {
            ui.displayWin();
            break;
        }
        if (mistakes >= 3)
        {
            ui.displayGameOver();
            break;
        }
    }
}

// Reads one line of numbers. Non-numeric input gives an empty list.
bool Game::readNumbers(vector<int> &numbers)
{
    string line;
    if (!getline(cin, line))
    {
        return false;
    }
    numbers.clear();
    stringstream stream(line);
    int x;
    while (stream >> x)
    {
        numbers.push_back(x);
    }
    if (!stream.eof())
    {
        numbers.clear();
    }
    return true;
}

void Game::showSolution()
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (board.isCellEmpty(r, c))
            {
                board.setCellValue(r, c, solution.getCellValue(r, c));
            }
        }
    }
    ui.displayBoard(board, mistakes);
    ui.displayMessage("Here is the solution.");
}

bool Game::processTurn()
{
    vector<int> input;
    ui.displayMessage("Enter row (or row col num) | 0 = exit, -1 = solve:");
    if (!readNumbers(input) || (input.size() == 1 && input[0] == 0))
    {
        isRunning = false;
        return false;
    }
    if (input.size() == 1 && input[0] == -1)
    {
        showSolution();
        return false;
    }
    if ((input.size() != 1 && input.size() != 3) || input[0] < 1 || input[0] > 9)
    {
        ui.displayMessage("Invalid input! Row must be 1-9.");
        return true;
    }

    int row = input[0];
    if (input.size() == 3)
    {
        handleMove(row, input[1], input[2]);
        return true;
    }

    while (true)
    {
        ui.displayMessage("Row " + to_string(row) + ": enter column and number (0 = back):");
        if (!readNumbers(input))
        {
            isRunning = false;
            return false;
        }
        if (input.size() == 1 && input[0] == 0)
        {
            return true; // change the row, no mistake counted
        }
        if (input.size() == 2)
        {
            handleMove(row, input[0], input[1]);
            return true;
        }
        ui.displayMessage("Type two numbers, like: 3 9");
    }
}

void Game::handleMove(int row, int col, int num)
{

    row = row - 1;
    col = col - 1;
    if (!board.isValidBounds(row, col) || num < 0 || num > 9)
    {
        ui.displayMessage("Invalid input! Row & Col must be 1-9, Number 0-9.");
        return;
    }
    if (board.isCellFixed(row, col))
    {
        ui.displayMessage("you can't change this number");
        return;
    }
    if (num == 0)
    {
        board.clearCell(row, col);
        return;
    }
    // any number already on the board is correct, so don't punish a wrong cell choice
    if (!board.isCellEmpty(row, col))
    {
        ui.displayMessage("This cell is already solved.");
        return;
    }

    if (num == solution.getCellValue(row, col))
    {
        board.setCellValue(row, col, num);
    }
    else
    {
        mistakes++;
        ui.displayMessage("Wrong move! Try again.");
    }
}

bool Game::checkWin()
{
    return board.isFull();
}

Game::Game()
{
    mistakes = 0;
    isRunning = true;
}

Game::~Game()
{
}

void Game::run()
{
    while (isRunning)
    {
        startNewGame();
        if (isRunning)
        {
            playLoop();
        }
    }
}
