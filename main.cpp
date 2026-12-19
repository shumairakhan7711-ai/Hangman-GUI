#include "raylib.h"

// ----- shared variables (the group agreed on these names) -----
int wrongGuesses = 0;   // how many wrong guesses so far
int score = 0;          // how many games won


// ---------- ZOEYA'S PART START ----------

// Draws the gallows and the stick figure.
// "wrong" is the number of wrong guesses (0 to 6)
void DrawHangman(int wrong)
{
    // DrawRectangle(x, y, width, height, color)
    // x = how far from the left, y = how far from the top

    // the gallows (always on screen)
    DrawRectangle(100, 400, 200, 5, BLACK);   // ground
    DrawRectangle(150, 100, 5, 300, BLACK);   // pole
    DrawRectangle(150, 100, 100, 5, BLACK);   // top beam
    DrawRectangle(250, 100, 5, 40, BLACK);    // rope

    // 1 wrong guess: draw the head
    if (wrong >= 1)
    {
        DrawCircle(252, 165, 25, BLACK);
    }

    // 2 wrong guesses: draw the body
    if (wrong >= 2)
    {
        DrawRectangle(250, 190, 5, 90, BLACK);
    }

    // 3 wrong guesses: draw the left arm
    if (wrong >= 3)
    {
        DrawRectangle(215, 210, 35, 5, BLACK);
    }

    // 4 wrong guesses: draw the right arm
    if (wrong >= 4)
    {
        DrawRectangle(255, 210, 35, 5, BLACK);
    }

    // 5 wrong guesses: draw the left leg
    if (wrong >= 5)
    {
        DrawRectangle(240, 280, 5, 60, BLACK);
    }

    // 6 wrong guesses: draw the right leg
    if (wrong >= 6)
    {
        DrawRectangle(262, 280, 5, 60, BLACK);
    }
}

// Shows the score on the top left of the screen
void DrawScore()
{
    // TextFormat puts the number inside the text.
    // %d gets replaced by the value of score.
    DrawText(TextFormat("Score: %d", score), 20, 20, 30, BLACK);
}

// Draws the Play Again button.
// Gives back true if the player clicked it, otherwise false.
bool PlayAgainButton()
{
    // draw the grey box and the words on it
    DrawRectangle(500, 350, 200, 50, LIGHTGRAY);
    DrawText("Play Again", 530, 363, 25, BLACK);

    // find out where the mouse is
    int mouseX = GetMouseX();
    int mouseY = GetMouseY();

    // start by saying "not clicked"
    bool clicked = false;

    // was the left mouse button pressed?
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        // is the mouse between the left and right edge of the box?
        if (mouseX > 500 && mouseX < 700)
        {
            // is the mouse between the top and bottom edge of the box?
            if (mouseY > 350 && mouseY < 400)
            {
                clicked = true;
            }
        }
    }

    return clicked;
}

// ---------- ZOEYA'S PART END ----------


// ----- this main is ONLY for testing my part alone -----
int main()
{
    InitWindow(800, 450, "Hangman test");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // SPACE = pretend the player guessed wrong
        if (IsKeyPressed(KEY_SPACE) && wrongGuesses < 6)
        {
            wrongGuesses = wrongGuesses + 1;
        }

        // W = pretend the player won
        if (IsKeyPressed(KEY_W))
        {
            score = score + 1;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawHangman(wrongGuesses);
        DrawScore();

        // if the button was clicked, start over
        if (PlayAgainButton() == true)
        {
            wrongGuesses = 0;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}