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


// ---------- HUMAIRA'S PART START ----------

// The three word lists (8 words each)
string animals[8] = {"ELEPHANT", "GIRAFFE", "TIGER", "MONKEY", "ZEBRA", "RABBIT", "DOLPHIN", "PENGUIN"};
string countries[8] = {"PAKISTAN", "CHINA", "BRAZIL", "EGYPT", "FRANCE", "JAPAN", "CANADA", "TURKEY"};
string fruits[8] = {"APPLE", "BANANA", "MANGO", "ORANGE", "GRAPES", "LEMON", "CHERRY", "PEACH"};

// Picks a random word from the chosen category
string PickRandomWord(int cat)
{
    int i = rand() % 8;   // random number from 0 to 7

    if (cat == 0)
    {
        return animals[i];
    }
    if (cat == 1)
    {
        return countries[i];
    }
    return fruits[i];
}

// Returns true if the letter is inside the secret word
bool LetterInWord(char letter)
{
    for (int i = 0; i < word.length(); i++)
    {
        if (word[i] == letter)
        {
            return true;
        }
    }
    return false;
}

// Returns true if the letter is already in guessedLetters
bool LetterIsGuessed(char letter)
{
    for (int i = 0; i < guessedLetters.length(); i++)
    {
        if (guessedLetters[i] == letter)
        {
            return true;
        }
    }
    return false;
}

// Returns true if every letter of the word has been guessed
bool IsWordGuessed()
{
    for (int i = 0; i < word.length(); i++)
    {
        if (LetterIsGuessed(word[i]) == false)
        {
            return false;   // found a letter that is still missing
        }
    }
    return true;
}

// Checks if the game is won or lost. Only works while playing,
// so the score changes only once per game.
void CheckWinLoss()
{
    if (gameState != 1)
    {
        return;
    }

    if (IsWordGuessed() == true)
    {
        gameState = 2;   // won
        score = score + 1;
    }
    else if (wrongGuesses >= 6)
    {
        gameState = 3;   // lost
        losses = losses + 1;
    }
}

// Handles one guessed letter
void CheckGuess(char letter)
{
    // ignore a letter that was already guessed
    if (LetterIsGuessed(letter) == true)
    {
        return;
    }

    // remember the letter
    guessedLetters = guessedLetters + letter;

    // a letter that is not in the word is a wrong guess
    if (LetterInWord(letter) == false)
    {
        wrongGuesses = wrongGuesses + 1;
    }

    CheckWinLoss();
}

// Looks at the keyboard. Keys A to Z are guesses, other keys are ignored.
void HandleKeys()
{
    for (int key = KEY_A; key <= KEY_Z; key++)
    {
        if (IsKeyPressed(key))
        {
            char letter = 'A' + (key - KEY_A);   // KEY_A is the first key, so this gives 'A' to 'Z'
            CheckGuess(letter);
        }
    }
}

// Draws the hint button. Returns true if it was clicked and a hint is left.
bool HintButton()
{
    string text = "Hint (" + to_string(hintsLeft) + " left)";

    if (hintsLeft > 0)
    {
        DrawButton(350, 400, 200, 50, text, ORANGE);
    }
    else
    {
        DrawButton(350, 400, 200, 50, text, GRAY);   // grey = no hints left
    }

    if (hintsLeft > 0 && ButtonClicked(350, 400, 200, 50))
    {
        return true;
    }
    return false;
}

// Reveals the first letter that is not guessed yet. It is not a wrong guess.
void UseHint()
{
    for (int i = 0; i < word.length(); i++)
    {
        if (LetterIsGuessed(word[i]) == false)
        {
            guessedLetters = guessedLetters + word[i];
            hintsLeft = hintsLeft - 1;
            break;   // only reveal one letter
        }
    }
    CheckWinLoss();   // the hint might have revealed the last letter
}

// ---------- HUMAIRA'S PART END ----------


// ---------- ZOEYA'S PART START ----------

// Draws the gallows and the stick figure.
// "wrong" is the number of wrong guesses (0 to 6)
void DrawHangman(int wrong)
{
    // DrawRectangle(x, y, width, height, color)
    // x = distance from the left, y = distance from the top

    // the gallows (always on screen)
    DrawRectangle(50, 500, 250, 8, BROWN);    // ground
    DrawRectangle(100, 150, 8, 350, BROWN);   // pole
    DrawRectangle(100, 150, 150, 8, BROWN);   // top beam
    DrawRectangle(242, 150, 6, 50, BROWN);    // rope

    // 1 wrong guess: head
    if (wrong >= 1)
    {
        DrawCircle(245, 225, 25, WHITE);
    }

    // 2 wrong guesses: body
    if (wrong >= 2)
    {
        DrawRectangle(242, 250, 6, 110, WHITE);
    }

    // 3 wrong guesses: left arm
    if (wrong >= 3)
    {
        DrawRectangle(205, 280, 37, 6, WHITE);
    }

    // 4 wrong guesses: right arm
    if (wrong >= 4)
    {
        DrawRectangle(248, 280, 37, 6, WHITE);
    }

    // 5 wrong guesses: left leg
    if (wrong >= 5)
    {
        DrawRectangle(228, 360, 6, 70, WHITE);
    }

    // 6 wrong guesses: right leg
    if (wrong >= 6)
    {
        DrawRectangle(256, 360, 6, 70, WHITE);
    }
}

// Shows the wins and losses at the top left
void DrawScore()
{
    // TextFormat puts the number inside the text: %d is replaced by the value
    DrawText(TextFormat("Wins: %d", score), 20, 20, 24, GOLD);
    DrawText(TextFormat("Losses: %d", losses), 20, 50, 24, GOLD);
}

// Draws the Play Again button. Returns true if it was clicked.
bool PlayAgainButton()
{
    DrawButton(350, 430, 200, 50, "Play Again", GREEN);
    return ButtonClicked(350, 430, 200, 50);
}

// Starts a new round. The score and losses are NOT reset.
void ResetGame()
{
    wrongGuesses = 0;
    guessedLetters = "";
    hintsLeft = 2;
    word = PickRandomWord(category);
    gameState = 1;
}

// ---------- ZOEYA'S PART END ----------


// ---------- ALEENA'S PART START ----------

// Gives the name of the chosen category
string GetCategoryName()
{
    if (category == 0)
    {
        return "Animals";
    }
    if (category == 1)
    {
        return "Countries";
    }
    return "Fruits";
}

// Main menu screen: Play, Select Category, Exit
void DrawMenu()
{
    DrawText("HANGMAN", 260, 100, 70, GOLD);
    DrawText(TextFormat("Category: %s", GetCategoryName().c_str()), 300, 190, 24, WHITE);

    DrawButton(300, 250, 200, 50, "Play", GREEN);
    DrawButton(300, 320, 200, 50, "Select Category", BLUE);
    DrawButton(300, 390, 200, 50, "Exit", RED);

    if (ButtonClicked(300, 250, 200, 50))
    {
        ResetGame();       // start a round (this also sets gameState to 1)
    }
    if (ButtonClicked(300, 320, 200, 50))
    {
        gameState = 4;     // go to the category screen
    }
    if (ButtonClicked(300, 390, 200, 50))
    {
        exitGame = true;
    }
}

// Category screen: Animals, Countries, Fruits, Back
void DrawCategoryScreen()
{
    DrawText("Choose a Category", 210, 100, 50, GOLD);
    DrawText(TextFormat("Current: %s", GetCategoryName().c_str()), 300, 170, 24, WHITE);

    DrawButton(300, 220, 200, 50, "Animals", BLUE);
    DrawButton(300, 290, 200, 50, "Countries", BLUE);
    DrawButton(300, 360, 200, 50, "Fruits", BLUE);
    DrawButton(300, 450, 200, 50, "Back", GRAY);

    if (ButtonClicked(300, 220, 200, 50))
    {
        category = 0;
        gameState = 0;     // back to the menu
    }
    if (ButtonClicked(300, 290, 200, 50))
    {
        category = 1;
        gameState = 0;
    }
    if (ButtonClicked(300, 360, 200, 50))
    {
        category = 2;
        gameState = 0;
    }
    if (ButtonClicked(300, 450, 200, 50))
    {
        gameState = 0;
    }
}

// Draws the word: a line for each letter, and the letter itself if guessed.
// Also draws the wrong letters.
void DrawWord()
{
    for (int i = 0; i < word.length(); i++)
    {
        int x = 350 + i * 50;

        if (LetterIsGuessed(word[i]) == true)
        {
            DrawText(TextFormat("%c", word[i]), x + 5, 215, 40, WHITE);
        }
        DrawRectangle(x, 260, 36, 4, WHITE);   // the line under the letter
    }

    // wrong letters
    DrawText("Wrong letters:", 350, 300, 22, LIGHTGRAY);
    int letterX = 350;
    for (int i = 0; i < guessedLetters.length(); i++)
    {
        if (LetterInWord(guessedLetters[i]) == false)
        {
            DrawText(TextFormat("%c", guessedLetters[i]), letterX, 330, 30, RED);
            letterX = letterX + 30;
        }
    }
}

// The screen where the game is played
void DrawGameScreen()
{
    DrawText(TextFormat("Category: %s", GetCategoryName().c_str()), 350, 20, 24, WHITE);
    DrawScore();
    DrawHangman(wrongGuesses);
    DrawWord();
    DrawText(TextFormat("Wrong guesses: %d / 6", wrongGuesses), 350, 365, 22, WHITE);

    if (HintButton() == true)
    {
        UseHint();
    }
}

// The screen after the game is won or lost
void DrawResultScreen()
{
    if (gameState == 2)
    {
        DrawText("YOU WON!", 350, 100, 60, GREEN);
    }
    else
    {
        DrawText("YOU LOST!", 350, 100, 60, RED);
    }

    DrawText(TextFormat("The word was: %s", word.c_str()), 350, 200, 30, WHITE);
    DrawScore();
    DrawHangman(wrongGuesses);

    DrawButton(350, 500, 200, 50, "Main Menu", BLUE);

    if (PlayAgainButton() == true)
    {
        ResetGame();
    }
    if (ButtonClicked(350, 500, 200, 50))
    {
        gameState = 0;
    }
}

// ---------- ALEENA'S PART END ----------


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
