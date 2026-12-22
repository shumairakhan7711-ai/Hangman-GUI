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
