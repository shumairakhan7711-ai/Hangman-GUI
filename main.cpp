#include "raylib.h"
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cctype>
using namespace std;

struct Game
{
    string word;
    bool used[26];    // which letters are already guessed
    int wrong;        // wrong guesses
    int state;        // 0 = playing, 1 = won, 2 = lost
    int score;
    int best;
    int difficulty;   // 0 = Easy, 1 = Medium, 2 = Hard
};

// FILE HANDLING: read the words from words.txt
int loadWords(string words[], int maxWords)
{
    int count = 0;
    string w;
    ifstream file("words.txt");

    while (count < maxWords && file >> w)
    {
        bool ok = (w.length() <= 12);
        for (int i = 0; i < (int)w.length(); i++)
        {
            if (!isalpha((unsigned char)w[i]))
                ok = false;
            else
                w[i] = toupper(w[i]);
        }
        if (ok)
        {
            words[count] = w;
            count++;
        }
    }
    file.close();

    // if the file is missing, use these words
    if (count == 0)
    {
        words[0] = "APPLE";
        words[1] = "LAPTOP";
        words[2] = "KEYBOARD";
        words[3] = "COMPUTER";
        words[4] = "PROGRAMMING";
        count = 5;
    }
    return count;
}

// FILE HANDLING: read the best score
int loadBest()
{
    int best = 0;
    ifstream file("best.txt");
    if (file)
    {
        file >> best;
    }
    file.close();
    return best;
}

// FILE HANDLING: save the best score
void saveBest(int best)
{
    ofstream file("best.txt");
    file << best;
    file.close();
}

bool fitsDifficulty(string w, int d)
{
    int len = w.length();
    if (d == 0) return len <= 5;
    if (d == 1) return len >= 6 && len <= 8;
    return len >= 9;
}

// POINTER: start a new round
void newGame(Game *g, string words[], int count)
{
    int index = rand() % count;
    int tries = 0;
    while (!fitsDifficulty(words[index], g->difficulty) && tries < 200)
    {
        index = rand() % count;
        tries++;
    }
    g->word = words[index];

    for (int i = 0; i < 26; i++)
    {
        g->used[i] = false;
    }
    g->wrong = 0;
    g->state = 0;
}

// RECURSION: count the letters that are not guessed yet
int missingLetters(Game *g, int i)
{
    if (i == (int)g->word.length())
    {
        return 0;
    }
    int missing = 0;
    char c = g->word[i];
    if (!g->used[c - 'A'])
    {
        missing = 1;
    }
    return missing + missingLetters(g, i + 1);
}

// POINTER: handle one guessed letter
void guessLetter(Game *g, int index)
{
    if (g->state != 0 || g->used[index])
    {
        return;
    }
    g->used[index] = true;

    char letter = 'A' + index;
    if (g->word.find(letter) == string::npos)
    {
        g->wrong++;
    }

    if (missingLetters(g, 0) == 0)
    {
        g->state = 1;
        g->score += 10;
        if (g->score > g->best)
        {
            g->best = g->score;
            saveBest(g->best);
        }
    }
    else if (g->wrong >= 6)
    {
        g->state = 2;
    }
}

void drawButton(Rectangle box, string text, Color color, int fontSize, Vector2 mouse)
{
    if (CheckCollisionPointRec(mouse, box))
    {
        color = ColorBrightness(color, 0.25f);
    }
    DrawRectangleRounded(box, 0.3f, 8, color);
    int tw = MeasureText(text.c_str(), fontSize);
    DrawText(text.c_str(), (int)(box.x + (box.width - tw) / 2),
             (int)(box.y + (box.height - fontSize) / 2), fontSize, WHITE);
}

void drawHangman(int wrong, int state)
{
    // gallows
    DrawRectangle(40, 500, 220, 12, BROWN);
    DrawRectangle(80, 120, 12, 380, BROWN);
    DrawRectangle(80, 120, 150, 12, BROWN);
    DrawRectangle(222, 132, 4, 40, BEIGE);

    // body parts, one for each wrong guess
    if (wrong >= 1)
    {
        DrawCircleLines(224, 205, 30, WHITE);
        DrawCircleLines(224, 205, 29, WHITE);
    }
    if (wrong >= 2) DrawLineEx(Vector2{224, 235}, Vector2{224, 340}, 4, WHITE);
    if (wrong >= 3) DrawLineEx(Vector2{224, 260}, Vector2{185, 310}, 4, WHITE);
    if (wrong >= 4) DrawLineEx(Vector2{224, 260}, Vector2{263, 310}, 4, WHITE);
    if (wrong >= 5) DrawLineEx(Vector2{224, 340}, Vector2{190, 420}, 4, WHITE);
    if (wrong >= 6) DrawLineEx(Vector2{224, 340}, Vector2{258, 420}, 4, WHITE);

    // sad face when the game is lost
    if (state == 2)
    {
        DrawLine(210, 195, 220, 205, WHITE);
        DrawLine(220, 195, 210, 205, WHITE);
        DrawLine(228, 195, 238, 205, WHITE);
        DrawLine(238, 195, 228, 205, WHITE);
        DrawLine(212, 225, 236, 225, WHITE);
    }
}

int main()
{
    srand(time(NULL));

    string words[100];
    int count = loadWords(words, 100);

    string diffNames[3] = {"Easy", "Medium", "Hard"};

    Game game;
    game.score = 0;
    game.best = loadBest();
    game.difficulty = 0;
    newGame(&game, words, count);

    bool exitGame = false;

    InitWindow(800, 600, "Hangman Game");
    SetTargetFPS(60);

    Rectangle newBox = {300, 535, 150, 45};
    Rectangle resetBox = {465, 535, 150, 45};
    Rectangle exitBox = {630, 535, 150, 45};
    Rectangle diffBox = {620, 115, 150, 65};

    while (!WindowShouldClose() && !exitGame)
    {
        Vector2 mouse = GetMousePosition();
        bool clicked = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

        // ---------- input ----------
        if (game.state == 0)
        {
            // keyboard letters
            for (int k = KEY_A; k <= KEY_Z; k++)
            {
                if (IsKeyPressed(k))
                {
                    guessLetter(&game, k - KEY_A);
                }
            }
            // mouse clicks on the letter buttons
            for (int i = 0; i < 26; i++)
            {
                Rectangle box = {320.0f + (i % 7) * 65, 315.0f + (i / 7) * 52, 55, 46};
                if (clicked && CheckCollisionPointRec(mouse, box))
                {
                    guessLetter(&game, i);
                }
            }
        }
        else if (IsKeyPressed(KEY_ENTER))
        {
            newGame(&game, words, count);
        }

        if (clicked)
        {
            if (CheckCollisionPointRec(mouse, newBox))
            {
                newGame(&game, words, count);
            }
            if (CheckCollisionPointRec(mouse, resetBox))
            {
                game.score = 0;
                newGame(&game, words, count);
            }
            if (CheckCollisionPointRec(mouse, exitBox))
            {
                exitGame = true;
            }
            if (CheckCollisionPointRec(mouse, diffBox))
            {
                game.difficulty = (game.difficulty + 1) % 3;
                newGame(&game, words, count);
            }
        }

        // ---------- drawing ----------
        BeginDrawing();
        ClearBackground(Color{12, 16, 45, 255});

        string bestText = "Best Score: " + to_string(game.best);
        DrawText(bestText.c_str(), 20, 20, 20, WHITE);

        // title
        DrawRectangleRounded(Rectangle{230, 15, 340, 75}, 0.3f, 8, Color{200, 120, 30, 255});
        DrawText("HANGMAN", 275, 22, 40, GOLD);
        DrawText("Guess the Word!", 300, 64, 20, WHITE);

        drawHangman(game.wrong, game.state);

        // score, attempts and difficulty panel
        DrawRectangleRounded(Rectangle{300, 110, 480, 75}, 0.2f, 8, Color{25, 35, 90, 255});
        DrawText("Score", 320, 120, 16, LIGHTGRAY);
        DrawText(to_string(game.score).c_str(), 320, 145, 30, GOLD);
        DrawText("Attempts", 470, 120, 16, LIGHTGRAY);
        string attempts = to_string(game.wrong) + " / 6";
        DrawText(attempts.c_str(), 470, 145, 30, GOLD);
        DrawText("Difficulty (click)", 625, 120, 16, LIGHTGRAY);
        DrawText(diffNames[game.difficulty].c_str(), 625, 145, 30, GREEN);

        // word panel
        DrawRectangleRounded(Rectangle{300, 195, 480, 80}, 0.2f, 8, Color{25, 35, 90, 255});
        for (int i = 0; i < (int)game.word.length(); i++)
        {
            int x = 320 + i * 38;
            char c = game.word[i];
            string letter(1, c);

            if (game.used[c - 'A'])
            {
                DrawText(letter.c_str(), x, 205, 40, WHITE);
            }
            else if (game.state == 2)
            {
                DrawText(letter.c_str(), x, 205, 40, RED);
            }
            DrawRectangle(x, 250, 30, 4, WHITE);
        }

        // message
        if (game.state == 0)
        {
            DrawText("Click a letter or press a key", 320, 283, 18, LIGHTGRAY);
        }
        else if (game.state == 1)
        {
            DrawText("You Won!  +10 points   (ENTER = next word)", 320, 283, 18, GREEN);
        }
        else
        {
            string msg = "You Lost!  The word was " + game.word;
            DrawText(msg.c_str(), 320, 283, 18, RED);
        }

        // 26 letter buttons
        for (int i = 0; i < 26; i++)
        {
            Rectangle box = {320.0f + (i % 7) * 65, 315.0f + (i / 7) * 52, 55, 46};
            string letter(1, (char)('A' + i));

            if (game.used[i])
            {
                drawButton(box, letter, Color{60, 60, 80, 255}, 28, Vector2{-1, -1});
            }
            else
            {
                drawButton(box, letter, Color{40, 90, 220, 255}, 28, mouse);
            }
        }

        // bottom buttons
        drawButton(newBox, "New Game", Color{70, 70, 200, 255}, 22, mouse);
        drawButton(resetBox, "Reset", Color{30, 140, 220, 255}, 22, mouse);
        drawButton(exitBox, "Exit", Color{210, 30, 40, 255}, 22, mouse);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}