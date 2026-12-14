#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cmath>
#include <thread>
#include <chrono>
#include <conio.h>
#include <atomic>
#include <windows.h>
#include <cstdlib>
#include <ctime>

#include "solar_system.h"

using namespace std;

// COLOURS
const string RESET = "\033[0m";
const string PURPLE = "\033[35m";
const string CYAN = "\033[36m";
const string YELLOW = "\033[93m";
const string GREY = "\033[90m";
const string GOLD = "\033[93m";
const string WHITE = "\033[97m";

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

vector<string> loadMiniPlanet(string filename)
{
    vector<string> art;
    ifstream file("ascii/mini/" + filename);

    if (!file)
    {
        return art;
    }

    string line;

    while (getline(file, line))
    {
        art.push_back(line);
    }

    file.close();

    return art;
}

vector<vector<string>> planetArt =
{
    loadMiniPlanet("mercury.txt"),
    loadMiniPlanet("venus.txt"),
    loadMiniPlanet("earth.txt"),
    loadMiniPlanet("mars.txt"),
    loadMiniPlanet("jupiter.txt"),
    loadMiniPlanet("saturn.txt"),
    loadMiniPlanet("uranus.txt"),
    loadMiniPlanet("neptune.txt")
};

void drawPlanet(vector<string> art, int centerX, int centerY,
                vector<string>& screen,
                vector<vector<string>>& screenColors,
                string color)
{
    int height = art.size();

    for (int row = 0; row < height; row++)
    {
        size_t first = art[row].find_first_not_of(' ');
        size_t last = art[row].find_last_not_of(' ');

        if (first == string::npos)
            continue;

        int visibleWidth = last - first + 1;

        int startX = centerX - visibleWidth / 2;
        int y = centerY - height / 2 + row;

        for (int col = first; col <= last; col++)
        {
            int x = startX + (col - first);

            if (x >= 0 && x < screen[0].length() &&
                y >= 0 && y < screen.size())
            {
                screen[y][x] = art[row][col];
                screenColors[y][x] = color;
            }
        }
    }
}

vector<pair<int, int>> stars;

void initialiseStars()
{
    stars.clear();

    for (int i = 0; i < 8; i++)
    {
        int x = rand() % 101;
        int y = rand() % 31;

        stars.push_back({x, y});
    }
}

// DRAW SOLAR SYSTEM
void drawFrame(double frame)
{
    const int width = 101;
    const int height = 31;

    const int cx = width / 2;
    const int cy = height / 2;

    vector<string> screen(height, string(width, ' '));
    vector<vector<string>> screenColors( height, vector<string>(width, ""));

    // Draw orbital paths
    for (int i = 0; i < 8; i++)
    {
        int rx = 9 + i * 5;
        int ry = 4 + (3 * i) / 2;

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
    vector<string> sunArt =
 {
    "   |  ",
    "--*O*--",
    "   |  "
 };

    drawPlanet(sunArt, cx, cy, screen, screenColors, GOLD);

   // Animate all eight planets
   for (int i = 0; i < 8; i++)
{
    double speed = 0.25 / (i + 1);
    double angle = frame * speed + i * 0.7;

    int rx = 9 + i * 5;
    int ry = 4 + (3 * i) / 2;

    int planetX = cx + rx * cos(angle);
    int planetY = cy + ry * sin(angle);

    drawPlanet(planetArt[i], planetX, planetY, screen, screenColors, planetColors[i]);
    drawPlanet(sunArt, cx, cy, screen, screenColors, GOLD);
}

// Draw background stars
for (auto star : stars)
{
    int x = star.first;
    int y = star.second;

    if (screen[y][x] == ' ')
        screen[y][x] = '*';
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

        if (screenColors[y][x] != "")
        {
            output += screenColors[y][x] + string(1, symbol) + RESET;
        }
        else if (symbol >= '1' && symbol <= '8')
            output += planetColors[symbol - '1'] + string(1, symbol) + RESET;
        else if (symbol == '+')
            output += WHITE + string(1, symbol) + RESET;
        else if (symbol == '*')
            output += WHITE + string(1, symbol) + RESET;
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
    srand(time(0));
   initialiseStars();
   auto lastTwinkle = chrono::steady_clock::now();
    system("cls");

    while (true)
{
    auto now = chrono::steady_clock::now();

    if (chrono::duration_cast<chrono::milliseconds>(
        now - lastTwinkle).count() >= 800)
    {
        initialiseStars();
        lastTwinkle = now;
    }

    drawFrame(frame);

        frame += 0.15;

        if (_kbhit())
        {
            _getch();
            break;
        }

        std::this_thread::sleep_for(chrono::milliseconds(100));
    }

    system("cls");
}