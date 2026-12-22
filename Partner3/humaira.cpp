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
