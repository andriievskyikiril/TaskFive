#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <vector>
#include "raylib.h"

#pragma execution_character_set("utf-8")

using namespace std;

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 700;

const int CELL_SIZE = 100;
const int BOARD_X = 250;
const int BOARD_Y = 180;

// Режими гри
enum GameMode
{
    TWO_PLAYERS,
    VS_COMPUTER
};

// Ігрове поле
char board[9];

char currentPlayer = 'X';

GameMode gameMode = TWO_PLAYERS;

bool gameOver = false;
bool inMenu = true;

string message = "";

Font gameFont;

// Кнопки
Rectangle twoPlayersButton = { 250, 300, 300, 65 };
Rectangle computerButton = { 250, 390, 300, 65 };

Rectangle newGameButton = { 220, 570, 170, 55 };
Rectangle menuButton = { 410, 570, 170, 55 };


// Очищення ігрового поля
void ResetBoard()
{
    for (int i = 0; i < 9; i++)
    {
        board[i] = ' ';
    }

    currentPlayer = 'X';
    gameOver = false;

    message = "Хід гравця X";
}


// Перевірка переможця
char CheckWinner()
{
    int combinations[8][3] =
    {
        { 0, 1, 2 },
        { 3, 4, 5 },
        { 6, 7, 8 },

        { 0, 3, 6 },
        { 1, 4, 7 },
        { 2, 5, 8 },

        { 0, 4, 8 },
        { 2, 4, 6 }
    };

    for (int i = 0; i < 8; i++)
    {
        int a = combinations[i][0];
        int b = combinations[i][1];
        int c = combinations[i][2];

        if (board[a] != ' ' &&
            board[a] == board[b] &&
            board[b] == board[c])
        {
            return board[a];
        }
    }

    return ' ';
}


// Перевірка вільних клітинок
bool IsBoardFull()
{
    for (int i = 0; i < 9; i++)
    {
        if (board[i] == ' ')
            return false;
    }

    return true;
}


// Перевірка завершення гри
void CheckGameOver()
{
    char winner = CheckWinner();

    if (winner != ' ')
    {
        gameOver = true;

        if (gameMode == VS_COMPUTER)
        {
            if (winner == 'X')
                message = "Ви перемогли!";
            else
                message = "Комп'ютер переміг!";
        }
        else
        {
            message = "Переміг гравець ";
            message += winner;
            message += "!";
        }

        return;
    }

    if (IsBoardFull())
    {
        gameOver = true;
        message = "Нічия!";
    }
}


// Алгоритм minimax для комп'ютера
int Minimax(bool isMaximizing)
{
    char winner = CheckWinner();

    if (winner == 'O')
        return 10;

    if (winner == 'X')
        return -10;

    if (IsBoardFull())
        return 0;

    if (isMaximizing)
    {
        int bestScore = -1000;

        for (int i = 0; i < 9; i++)
        {
            if (board[i] == ' ')
            {
                board[i] = 'O';

                int score = Minimax(false);

                board[i] = ' ';

                if (score > bestScore)
                    bestScore = score;
            }
        }

        return bestScore;
    }
    else
    {
        int bestScore = 1000;

        for (int i = 0; i < 9; i++)
        {
            if (board[i] == ' ')
            {
                board[i] = 'X';

                int score = Minimax(true);

                board[i] = ' ';

                if (score < bestScore)
                    bestScore = score;
            }
        }

        return bestScore;
    }
}


// Хід комп'ютера
void ComputerMove()
{
    int bestMove = -1;
    int bestScore = -1000;

    for (int i = 0; i < 9; i++)
    {
        if (board[i] == ' ')
        {
            board[i] = 'O';

            int score = Minimax(false);

            board[i] = ' ';

            if (score > bestScore)
            {
                bestScore = score;
                bestMove = i;
            }
        }
    }

    if (bestMove != -1)
    {
        board[bestMove] = 'O';
    }

    CheckGameOver();
}


// Хід гравця
void PlayerMove(int index)
{
    if (gameOver || board[index] != ' ')
        return;

    board[index] = currentPlayer;

    CheckGameOver();

    if (gameOver)
        return;

    if (gameMode == TWO_PLAYERS)
    {
        if (currentPlayer == 'X')
            currentPlayer = 'O';
        else
            currentPlayer = 'X';

        message = "Хід гравця ";
        message += currentPlayer;
    }
    else
    {
        // Після ходу X комп'ютер робить хід за O
        ComputerMove();

        if (!gameOver)
            message = "Ваш хід!";
    }
}


// Малювання тексту
void DrawGameText(
    const string& text,
    int x,
    int y,
    int size,
    Color color)
{
    DrawTextEx(
        gameFont,
        text.c_str(),
        Vector2{ (float)x, (float)y },
        (float)size,
        1,
        color
    );
}


// Малювання тексту по центру
void DrawCenteredText(
    const string& text,
    int y,
    int size,
    Color color)
{
    Vector2 textSize = MeasureTextEx(
        gameFont,
        text.c_str(),
        (float)size,
        1
    );

    DrawTextEx(
        gameFont,
        text.c_str(),
        Vector2{
            SCREEN_WIDTH / 2 - textSize.x / 2,
            (float)y
        },
        (float)size,
        1,
        color
    );
}


// Малювання кнопки
void DrawButton(Rectangle rect, const string& text)
{
    Vector2 mouse = GetMousePosition();

    bool hovered = CheckCollisionPointRec(mouse, rect);

    Color color = hovered ? SKYBLUE : BLUE;

    DrawRectangleRounded(rect, 0.2f, 10, color);

    Vector2 textSize = MeasureTextEx(
        gameFont,
        text.c_str(),
        22,
        1
    );

    DrawTextEx(
        gameFont,
        text.c_str(),
        Vector2{
            rect.x + rect.width / 2 - textSize.x / 2,
            rect.y + rect.height / 2 - textSize.y / 2
        },
        22,
        1,
        WHITE
    );
}


// Малювання ігрового поля
void DrawBoard()
{
    // Лінії поля
    for (int i = 1; i < 3; i++)
    {
        DrawLine(
            BOARD_X + i * CELL_SIZE,
            BOARD_Y,
            BOARD_X + i * CELL_SIZE,
            BOARD_Y + CELL_SIZE * 3,
            DARKBLUE
        );

        DrawLine(
            BOARD_X,
            BOARD_Y + i * CELL_SIZE,
            BOARD_X + CELL_SIZE * 3,
            BOARD_Y + i * CELL_SIZE,
            DARKBLUE
        );
    }

    // Малювання X та O
    for (int i = 0; i < 9; i++)
    {
        int row = i / 3;
        int col = i % 3;

        int x = BOARD_X + col * CELL_SIZE;
        int y = BOARD_Y + row * CELL_SIZE;

        if (board[i] != ' ')
        {
            string symbol(1, board[i]);

            Vector2 textSize = MeasureTextEx(
                gameFont,
                symbol.c_str(),
                65,
                1
            );

            Color symbolColor =
                board[i] == 'X' ? BLUE : RED;

            DrawTextEx(
                gameFont,
                symbol.c_str(),
                Vector2{
                    x + CELL_SIZE / 2 - textSize.x / 2,
                    y + CELL_SIZE / 2 - textSize.y / 2
                },
                65,
                1,
                symbolColor
            );
        }
    }
}


// Головне меню
void DrawMenu()
{
    ClearBackground(Color{ 245, 248, 255, 255 });

    DrawCenteredText(
        "ГРА «ХРЕСТИКИ-НУЛИКИ»",
        130,
        34,
        DARKBLUE
    );

    DrawCenteredText(
        "Оберіть режим гри:",
        235,
        24,
        DARKGRAY
    );

    DrawButton(twoPlayersButton, "Гра на двох");

    DrawButton(computerButton, "Гра проти комп'ютера");

    DrawCenteredText(
        "Гарної гри!",
        500,
        22,
        DARKGREEN
    );
}


// Ігровий екран
void DrawGame()
{
    ClearBackground(Color{ 245, 248, 255, 255 });

    DrawCenteredText(
        "ХРЕСТИКИ-НУЛИКИ",
        35,
        32,
        DARKBLUE
    );

    DrawCenteredText(
        message,
        115,
        24,
        DARKGREEN
    );

    DrawBoard();

    DrawButton(newGameButton, "Нова гра");

    DrawButton(menuButton, "Головне меню");
}


// Головна функція
int main()
{
    InitWindow(
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        "Гра Хрестики-нулики"
    );

    SetTargetFPS(60);

    // Завантаження українського шрифту
    int codepoints[352];

    for (int i = 0; i < 96; i++)
        codepoints[i] = 32 + i;

    for (int i = 0; i < 256; i++)
        codepoints[96 + i] = 1024 + i;

    gameFont = LoadFontEx(
        "C:/Windows/Fonts/arial.ttf",
        32,
        codepoints,
        352
    );

    if (gameFont.texture.id == 0)
    {
        CloseWindow();
        return 1;
    }

    ResetBoard();

    // Основний цикл програми
    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();

        bool mousePressed =
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        if (inMenu)
        {
            // Вибір режиму гри
            if (mousePressed)
            {
                if (CheckCollisionPointRec(
                    mouse,
                    twoPlayersButton))
                {
                    gameMode = TWO_PLAYERS;

                    ResetBoard();

                    inMenu = false;
                }

                else if (CheckCollisionPointRec(
                    mouse,
                    computerButton))
                {
                    gameMode = VS_COMPUTER;

                    ResetBoard();

                    inMenu = false;
                }
            }
        }
        else
        {
            // Натискання на ігрове поле
            if (mousePressed && !gameOver)
            {
                if (mouse.x >= BOARD_X &&
                    mouse.x < BOARD_X + CELL_SIZE * 3 &&
                    mouse.y >= BOARD_Y &&
                    mouse.y < BOARD_Y + CELL_SIZE * 3)
                {
                    int col =
                        (int)(mouse.x - BOARD_X) / CELL_SIZE;

                    int row =
                        (int)(mouse.y - BOARD_Y) / CELL_SIZE;

                    int index = row * 3 + col;

                    // У режимі проти комп'ютера
                    // гравець може робити хід лише за X
                    if (gameMode == TWO_PLAYERS ||
                        currentPlayer == 'X')
                    {
                        PlayerMove(index);
                    }
                }
            }

            // Кнопка нової гри
            if (mousePressed &&
                CheckCollisionPointRec(mouse, newGameButton))
            {
                ResetBoard();
            }

            // Повернення в головне меню
            if (mousePressed &&
                CheckCollisionPointRec(mouse, menuButton))
            {
                inMenu = true;
            }
        }

        // Малювання
        BeginDrawing();

        if (inMenu)
            DrawMenu();
        else
            DrawGame();

        EndDrawing();
    }

    UnloadFont(gameFont);

    CloseWindow();

    return 0;
}