#include "UI.h"
#include <iostream>
using namespace std;

UI::UI()
{
}

UI::~UI()
{
}

void UI::displayMenu()
{
    cout << "\n=====================================\n";
    cout << "            SUDOKU GAME              \n";
    cout << "=====================================\n";
    cout << "Select Difficulty:\n";
    cout << "  1. Easy\n";
    cout << "  2. Medium\n";
    cout << "  3. Hard\n";
    cout << "  4. Extreme\n";
    cout << "  0. Exit\n";
    cout << "-------------------------------------\n";
    cout << "Enter choice: ";
}

void UI::displayBoard(Board& board, int mistakes)
{
    cout << "\nMistakes: " << mistakes << " / 3\n";
    cout << "       1   2   3     4   5   6     7   8   9\n";
    cout << "     +-------------+-------------+-------------+\n";

    for (int r = 0; r < 9; r++) {
        cout << "  " << (r + 1) << "  | ";

        for (int c = 0; c < 9; c++) {
            int val = board.getCellValue(r, c);

            if (val == 0) {
                cout << " . ";
            } else if (board.isCellFixed(r, c)) {
                cout << "[" << val << "]";
            } else {
                cout << " " << val << " ";
            }

            if ((c + 1) % 3 == 0) {
                cout << " | ";
            } else {
                cout << " ";
            }
        }

        cout << "\n";

        if ((r + 1) % 3 == 0) {
            cout << "     +-------------+-------------+-------------+\n";
        }
    }

    cout << "\nCommands:\n";
    cout << "  [row col num] -> Place number (e.g. 1 3 9)\n";
    cout << "  [row col 0]   -> Clear cell   (e.g. 1 3 0)\n";
    cout << "  [0] after row -> Back, change the row\n";
    cout << "  [-1]          -> Show solution, back to menu\n";
    cout << "  [0]           -> Exit Game\n";
    cout << "-------------------------------------------------\n";
}

void UI::displayMessage(const string& message)
{
    cout << "\n>> " << message << "\n";
}

void UI::displayWin()
{
    cout << "\n=====================================\n";
    cout << "   CONGRATULATIONS! YOU SOLVED IT!   \n";
    cout << "=====================================\n";
}

void UI::displayGameOver()
{
    cout << "\n=====================================\n";
    cout << "     GAME OVER! (3/3 Mistakes)       \n";
    cout << "=====================================\n";
}