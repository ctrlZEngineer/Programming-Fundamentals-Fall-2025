#include <iostream>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX_LEN = 200;

void gotoRowCol(int rpos, int cpos)
{
    COORD scrn;
    HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    scrn.X = cpos;
    scrn.Y = rpos;
    SetConsoleCursorPosition(hOutput, scrn);
}

bool onDiagonalBarrier(int r, int c)
{
    if (r >= 28 && r <= 34 && c == 140 + (r - 28))
    {
        return true;
    }
    if (r >= 12 && r <= 19 && c == 35 + (r - 12))
    {
        return true;
    }
    if (r >= 33 && r <= 39 && c == 42 + (r - 33))
    {
        return true;
    }
    return false;
}

bool collision(int r, int c)
{
    if (r <= 6 || r >= 40 || c <= 6 || c >= 180)
    {
        return true;
    }
    if (r == 12 && c >= 7 && c <= 35)
    {
        return true;
    }
    if (c == 25 && r >= 17 && r <= 29)
    {
        return true;
    }
    if (r == 25 && c >= 7 && c <= 25)
    {
        return true;
    }
    if (r == 12 && c >= 161 && c <= 179)
    {
        return true;
    }
    if (c == 161 && r >= 17 && r <= 24)
    {
        return true;
    }
    if (r == 25 && c >= 161 && c <= 179)
    {
        return true;
    }
    if (c == 120 && r >= 13 && r <= 39)
    {
        return true;
    }
    if (c == 104 && r >= 7 && r <= 30)
    {
        return true;
    }
    if (r == 19 && c >= 85 && c <= 104)
    {
        return true;
    }
    if (r == 28 && c >= 120 && c <= 140)
    {
        return true;
    }
    if (r == 34 && c >= 146 && c <= 155)
    {
        return true;
    }
    if (c == 85 && r >= 12 && r <= 25)
    {
        return true;
    }
    if (c == 42 && r >= 22 && r <= 32)
    {
        return true;
    }
    if (r == 26 && c >= 70 && c <= 85)
    {
        return true;
    }
    if (c == 70 && r >= 27 && r <= 35)
    {
        return true;
    }
    if (r == 12 && c >= 55 && c <= 84)
    {
        return true;
    }
    if (onDiagonalBarrier(r, c))
    {
        return true;
    }
    return false;
}

bool onSnake(int r, int c, int segR[], int segC[], int length)
{
    for (int i = 0; i < length; i++)
    {
        if (segR[i] == r && segC[i] == c)
        {
            return true;
        }
    }
    return false;
}

void spawnFood(int &fr, int &fc, int segR[], int segC[], int length)
{
    do
    {
        fr = 7 + rand() % 33;
        fc = 7 + rand() % 173;
    }
    while (collision(fr, fc) || onSnake(fr, fc, segR, segC, length));

    gotoRowCol(fr, fc);
    cout << "*";
}

void snake(int &score)
{
    int segR[MAX_LEN];
    int segC[MAX_LEN];
    int length = 2;

    segR[0] = 20;
    segC[0] = 50;
    segR[1] = 20;
    segC[1] = 49;

    int direction = 0; // 0: right, 1: down, 2: left, 3: up
    bool running = true;

    gotoRowCol(segR[0], segC[0]);
    cout << "O";
    gotoRowCol(segR[1], segC[1]);
    cout << "o";

    int foodRow, foodCol;
    spawnFood(foodRow, foodCol, segR, segC, length);

    while (running)
    {
        if (_kbhit())
        {
            int key = _getch();
            if (key == 224 || key == 0)
            {
                key = _getch();
                if (key == 77 && direction != 2)
                {
                    direction = 0;
                }
                else if (key == 80 && direction != 3)
                {
                    direction = 1;
                }
                else if (key == 75 && direction != 0)
                {
                    direction = 2;
                }
                else if (key == 72 && direction != 1)
                {
                    direction = 3;
                }
            }
        }

        int nextR = segR[0];
        int nextC = segC[0];

        if (direction == 0)
        {
            nextC++;
        }
        else if (direction == 1)
        {
            nextR++;
        }
        else if (direction == 2)
        {
            nextC--;
        }
        else if (direction == 3)
        {
            nextR--;
        }

        bool ateFood = false;
        if (nextR == foodRow && nextC == foodCol)
        {
            ateFood = true;
        }

        int checkLen;
        if (ateFood)
        {
            checkLen = length;
        }
        else
        {
            checkLen = length - 1;
        }

        if (collision(nextR, nextC) || onSnake(nextR, nextC, segR, segC, checkLen))
        {
            running = false;
            break;
        }

        int prevTailR = segR[length - 1];
        int prevTailC = segC[length - 1];

        if (ateFood && length < MAX_LEN)
        {
            length++;
        }

        for (int i = length - 1; i > 0; i--)
        {
            segR[i] = segR[i - 1];
            segC[i] = segC[i - 1];
        }
        segR[0] = nextR;
        segC[0] = nextC;

        if (!ateFood)
        {
            gotoRowCol(prevTailR, prevTailC);
            cout << " ";
        }

        for (int i = 1; i < length; i++)
        {
            gotoRowCol(segR[i], segC[i]);
            cout << "o";
        }
        gotoRowCol(segR[0], segC[0]);
        cout << "O";

        if (ateFood)
        {
            score += 10;
            gotoRowCol(4, 160);
            cout << "Score: " << score << "   ";
            spawnFood(foodRow, foodCol, segR, segC, length);
        }

        Sleep(90);
    }

    gotoRowCol(41, 55);
    cout << "GAME OVER! Final Score: " << score << "   ";
}

void horizontal_barriers(int row, int starting_column, int ending_column)
{
    char A = 206;
    for (int a = starting_column; a <= ending_column; a++)
    {
        gotoRowCol(row, a);
        cout << A;
    }
}

void vertical_barriers(int column, int starting_row, int ending_row)
{
    char A = 206;
    for (int a = starting_row; a <= ending_row; a++)
    {
        gotoRowCol(a, column);
        cout << A;
    }
}

void diagonal_barriers(int starting_row, int ending_row, int column)
{
    char A = 206;
    for (int a = starting_row; a <= ending_row; a++)
    {
        gotoRowCol(a, column);
        cout << A;
        column++;
    }
}

void barriers()
{
    horizontal_barriers(12, 7, 35);
    vertical_barriers(25, 17, 29);
    horizontal_barriers(25, 7, 25);
    horizontal_barriers(12, 161, 179);
    vertical_barriers(161, 17, 24);
    horizontal_barriers(25, 161, 179);
    vertical_barriers(120, 13, 39);
    vertical_barriers(104, 7, 30);
    horizontal_barriers(19, 85, 104);
    horizontal_barriers(28, 120, 140);
    diagonal_barriers(28, 34, 140);
    horizontal_barriers(34, 146, 155);
    vertical_barriers(85, 12, 25);
    diagonal_barriers(12, 19, 35);
    vertical_barriers(42, 22, 32);
    diagonal_barriers(33, 39, 42);
    horizontal_barriers(26, 70, 85);
    vertical_barriers(70, 27, 35);
    horizontal_barriers(12, 55, 84);
}

void maze()
{
    char box = 219;
    gotoRowCol(3, 90);
    cout << "Nokia";
    gotoRowCol(4, 87);
    cout << "Snake Game";
    gotoRowCol(4, 160);
    cout << "Score: 0";

    for (int i = 6; i <= 180; i++)
    {
        gotoRowCol(6, i);
        cout << box;
    }
    for (int i = 7; i <= 40; i++)
    {
        gotoRowCol(i, 180);
        cout << box;
    }
    for (int i = 180; i >= 6; i--)
    {
        gotoRowCol(40, i);
        cout << box;
    }
    for (int i = 40; i >= 7; i--)
    {
        gotoRowCol(i, 6);
        cout << box;
    }

    barriers();
    int score = 0;
    snake(score);
}

int main()
{
    srand(time(0));
    maze();
    gotoRowCol(45, 0);
    return 0;
}
