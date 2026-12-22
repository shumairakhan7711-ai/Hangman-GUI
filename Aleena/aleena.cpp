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
