# Hangman Game (GUI)

A Hangman game with a graphical interface, made in C++ using the raylib library. Programming Fundamentals Lab semester project, Class CS-07A.

## Team Members

- Zoeya Shahid - 260201036
- Aleena Wasim - 260201060
- Humaira Khan - 260201038

## How to Play

1. Open the game and click Select Category to choose Animals, Countries or Fruits.
2. Click Play. A random word from that category appears as blank lines.
3. Press the keys A to Z on your keyboard to guess letters.
4. Every wrong guess draws the next part of the stick figure. After 6 wrong guesses you lose.
5. Click the Hint button to reveal one letter. You get 2 hints per game, and a hint is not a wrong guess.
6. When the game ends, the result screen shows the word. Click Play Again to continue, or Main Menu to go back.

## Features

- Main menu with Play, Select Category and Exit
- Three word categories: Animals, Countries, Fruits
- Random word selection
- Keyboard input, with guessed and wrong letters shown on screen
- Stick figure drawn in six stages
- Hint button, 2 uses per game
- Win and loss detection with a result screen
- Score counter for wins and losses
- Play Again button

## Screenshots

![Menu](output1.png)
![Gameplay](output2.png)
![Gameplay](output3.png)
![Gameplay](output4.png)
![Result](output5.png)

## Build

Linux / WSL:

    g++ main.cpp -o hangman -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

Windows (MSYS2 g++):

    g++ main.cpp -o hangman.exe -lraylib -lopengl32 -lgdi32 -lwinmm
