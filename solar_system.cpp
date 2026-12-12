#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <thread>
#include <chrono>
#include <conio.h>
#include <atomic>
#include <windows.h>

#include "solar_system.h"

using namespace std;

// COLOURS
const string RESET = "\033[0m";
const string PURPLE = "\033[35m";
const string CYAN = "\033[36m";
const string YELLOW = "\033[93m";
const string GREY = "\033[90m";

string planetColors[8] =
{
    "\033[37m",  // Mercury
    "\033[33m",  // Venus
    "\033[36m",  // Earth
    "\033[31m",  // Mars
    "\033[35m",  // Jupiter
    "\033[93m",  // Saturn
    "\033[34m",  // Uranus
    "\033[96m"   // Neptune
};

void setCursorPosition(int x, int y)
{
    COORD position;
    position.X = x;
    position.Y = y;

    SetConsoleCursorPosition(
        GetStdHandle(STD_OUTPUT_HANDLE),
        position
    );
}

// DRAW SOLAR SYSTEM
void drawFrame(double frame)
{
    const int width = 79;
    const int height = 25;

    const int cx = 39;
    const int cy = 12;

    vector<string> screen(height, string(width, ' '));

    // Draw orbital paths
    for (int i = 0; i < 8; i++)
    {
        int rx = 4 * (i + 1);
        int ry = (3 * (i + 1)) / 2;

        for (double angle = 0; angle < 6.28; angle += 0.01)
        {
            int x = cx + rx * cos(angle);
            int y = cy + ry * sin(angle);

            if (x >= 0 && x < width &&
                y >= 0 && y < height)
            {
                screen[y][x] = '.';
            }
        }
    }

    // Draw the Sun
    // Draw the Sun
screen[cy][cx] = '@';
screen[cy - 1][cx] = '*';
screen[cy + 1][cx] = '*';
screen[cy][cx - 1] = '*';
screen[cy][cx + 1] = '*';

    // Draw moving planets
    for (int i = 0; i < 8; i++)
    {
        double speed = 0.25 / (i + 1);
        double angle = frame * speed + i * 0.7;

        int rx = 4 * (i + 1);
        int ry = (3 * (i + 1)) / 2;
int x = cx + rx * cos(angle);
int y = cy + ry * sin(angle);

if (x >= 0 && x < width &&
    y >= 0 && y < height)
{
    screen[y][x] = '1' + i;
}
    }

// DISPLAY ANIMATION
string output;

output += PURPLE;
output += "              SOLARIS - SOLAR SYSTEM\n\n";
output += RESET;

for (int y = 0; y < height; y++)
{
    for (int x = 0; x < width; x++)
    {
        char symbol = screen[y][x];

        if (symbol == '@')
            output += "\033[93m" + string(1, symbol) + RESET;
        else if (symbol == '*')
            output += "\033[33m" + string(1, symbol) + RESET;
        else if (symbol >= '1' && symbol <= '8')
            output += planetColors[symbol - '1'] + string(1, symbol) + RESET;
        else if (symbol == '.')
            output += GREY + string(1, symbol) + RESET;
        else
            output += symbol;
    }

    output += "\n";
}

//Planet legend
output += "\n";
output += CYAN;
output += "  @ Sun   1 Mercury  2 Venus  3 Earth  4 Mars";
output += "\n  5 Jupiter  6 Saturn  7 Uranus  8 Neptune";
output += RESET;
output += "\n\n";
output += PURPLE;
output += "  Press any key to return to the menu.";
output += RESET;

HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
DWORD written;
COORD position = {0, 0};

SetConsoleCursorPosition(console, position);

WriteConsoleA(
    console,
    output.c_str(),
    output.length(),
    &written,
    NULL
);
}

// STATIC SOLAR SYSTEM
void animateSolarSystem()
{
    double frame = 0;

    system("cls");

    while (true)
    {
        drawFrame(frame);

        frame += 0.15;

        if (_kbhit())
        {
            _getch();
            break;
        }

        this_thread::sleep_for(chrono::milliseconds(100));
    }

    system("cls");
}