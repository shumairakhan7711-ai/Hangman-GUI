// Hangman Game with GUI (C++ and raylib)
// Team: Zoeya Shahid, Aleena Wasim, Humaira Khan
// Class CS-07A - Programming Fundamentals Lab project

#include "raylib.h"
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// ================= SHARED VARIABLES (everyone uses these names) =================
int wrongGuesses = 0;        // wrong guesses in this round (0 to 6)
int score = 0;               // number of games won
int losses = 0;              // number of games lost
string word = "";            // the secret word
string guessedLetters = "";  // every letter guessed so far (also hint letters)
int gameState = 0;           // 0 = menu, 1 = playing, 2 = won, 3 = lost, 4 = category screen
int category = 0;            // 0 = Animals, 1 = Countries, 2 = Fruits
int hintsLeft = 2;           // hints still available in this round
bool exitGame = false;       // becomes true when the player clicks Exit

// ================= SHARED HELPERS (buttons) =================

// Draws a coloured box with text in the middle of it
void DrawButton(int x, int y, int w, int h, string text, Color color)
{
    DrawRectangle(x, y, w, h, color);
    int textWidth = MeasureText(text.c_str(), 24);
    DrawText(text.c_str(), x + (w - textWidth) / 2, y + 13, 24, WHITE);
}

// Returns true if the left mouse button was clicked inside the box
bool ButtonClicked(int x, int y, int w, int h)
{
    bool clicked = false;

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        int mouseX = GetMouseX();
        int mouseY = GetMouseY();

        // is the mouse between the left and right edge?
        if (mouseX > x && mouseX < x + w)
        {
            // is the mouse between the top and bottom edge?
            if (mouseY > y && mouseY < y + h)
            {
                clicked = true;
            }
        }
    }
    return clicked;
}


#include "Partner3/humaira.cpp"


#include "Partner1/zoeya.cpp"


#include "Partner2/aleena.cpp"


int main()
{
    srand(time(NULL));   // so the random words are different every time

    InitWindow(800, 600, "Hangman Game");
    SetTargetFPS(60);

    while (WindowShouldClose() == false && exitGame == false)
    {
        // keyboard guesses only count while playing
        if (gameState == 1)
        {
            HandleKeys();
        }

        BeginDrawing();
        ClearBackground(DARKBLUE);

        // show the screen that matches gameState
        if (gameState == 0)
        {
            DrawMenu();
        }
        else if (gameState == 4)
        {
            DrawCategoryScreen();
        }
        else if (gameState == 1)
        {
            DrawGameScreen();
        }
        else
        {
            DrawResultScreen();   // gameState 2 (won) or 3 (lost)
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
