#include "planet_explorer.h"
#include "solar_system.h"
#include <iostream>
#include <conio.h>
#include <string>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
using namespace std;

const string RESET = "\033[0m";
const string BOLD = "\033[1m";
const string PURPLE = "\033[35m";
const string CYAN = "\033[36m";
const string GOLD = "\033[33m";
const string WHITE = "\033[37m";
const string ITALIC = "\033[3m";

void showTitle()
{
    cout << PURPLE << BOLD;

    cout << "\n";
    cout << "  *          .              *\n";
    cout << "       .           *\n";
    cout << "============================================\n";

    cout << CYAN << BOLD << ITALIC;

cout << CYAN << BOLD;

cout << "  _____    ___    _       ___     |----\\  _____    _____\n";
cout << " / ____|  / _ \\  | |     / _ \\    |     | |_   _|  / ____|\n";
cout << "| (___   | | | | | |    / /_\\ \\   |----/    | |   | (___  \n";
cout << " \\___ \\  | | | | | |    |  _  |   |   \\     | |    \\___ \\\n";
cout << " ____) | | |_| | | |___ | | | |   |    \\  _| |_   ____) |\n";
cout << "|_____/   \\___/  |_____||_| |_|   |     \\ |_____| |_____/\n";
cout << RESET;

    cout << GOLD << "       AN INTERACTIVE SOLAR SYSTEM EXPLORER\n";

    cout << PURPLE;
    cout << "============================================\n";
    cout << "      *           .             *\n";
    cout << RESET;
}

bool skipIntro = false;

void typeText(string message, int delay)
{
    for (int i = 0; i < message.length(); i++)
    {
        if (!skipIntro && _kbhit())
        {
            int key = _getch();

            if (key == 13)
            {
                skipIntro = true;
            }
        }

        cout << message[i];
        cout.flush();

        if (!skipIntro)
        {
            this_thread::sleep_for(
                chrono::milliseconds(delay)
            );
        }
    }
}

void showMenu()
{
    cout << PURPLE << BOLD << "\n";

    typeText("========================================", 25);

    cout << RESET << CYAN << "\n\n";

    typeText("  MAIN MENU", 80);
    cout << "\n\n" << RESET;

   cout << "  1. Explore Planets\n";
   cout << "  2. Solar System Animation\n";
   cout << "  3. Space Activities\n";
   cout << "  0. Exit\n";

    cout << "\n\n" << PURPLE;

    typeText("========================================", 25);

    cout << RESET << "\n";
}


void showStars()
{
    srand(time(0));

    cout << "\n";

    for (int i = 0; i < 30; i++)
    {
        int spaces = rand() % 70;
        int starType = rand() % 3;

        cout << string(spaces, ' ');

        if (starType == 0)
            cout << PURPLE << ".";
        else if (starType == 1)
            cout << CYAN << "*";
        else
            cout << WHITE << "+";

        cout.flush();

        this_thread::sleep_for(chrono::milliseconds(90));

        cout << "\n";
    }

    cout << RESET;
}


void loadingScreen()
{
    string message = "Initializing the universe";

    cout << CYAN << "\n\n";

    typeText(message, 40);

    typeText("...", 350);

    cout << RESET << "\n\n";
}


void welcomeScreen()
{
    showStars();

    loadingScreen();

    system("cls");

    cout << "\n\n";

    showTitle();

    cout << "\n\n" << GOLD;

    typeText("       Welcome, Space Explorer!", 60);

    cout << "\n\n" << CYAN;

    typeText("  Your journey through the universe begins", 60);

    typeText("...", 350);

    cout << RESET << "\n\n";

 if (!skipIntro)
{
    this_thread::sleep_for(chrono::milliseconds(800));
}

skipIntro = false;
}

void showTransition(string section)
{
    system("cls");

    cout << PURPLE << BOLD;

    typeText("========================================", 10);

    cout << CYAN << "\n\n";

    typeText("       ENTERING " + section, 35);

    cout << "\n\n" << GOLD;

    typeText("       Preparing your journey", 35);
    typeText("...", 350);

    cout << RESET << "\n\n";

    this_thread::sleep_for(chrono::milliseconds(800));
}

void returnToMenu()
{
    system("cls");

    cout << PURPLE << BOLD;

    typeText("========================================", 10);

    cout << "\n\n" << CYAN;

    typeText("       RETURNING TO MAIN MENU", 35);

    cout << "\n\n" << GOLD;

    typeText("       See you in a moment", 35);
    typeText("...", 250);

    cout << RESET << "\n\n";

    this_thread::sleep_for(chrono::milliseconds(800));

    system("cls");
}


int main()
{
    welcomeScreen();

    int choice;

    do
    {
        showMenu();

        cout << CYAN << "\nEnter your choice: " << RESET;
        cin >> choice;

        switch (choice)
        {
            case 1:
                showTransition("PLANET EXPLORER");
                explorePlanet();
                returnToMenu();
                break;

            case 2:
                showTransition("SOLAR SYSTEM ANIMATION");
                animateSolarSystem();
                returnToMenu();
                break;

            case 3:
                showTransition("SPACE ACTIVITIES");
                cout << "\nSpace Activities coming soon!\n";
                returnToMenu();
                break;

            case 0:
                cout << GOLD << "\n\n";
                typeText("       Goodbye, Space Explorer!", 40);
                cout << "\n";
                typeText("       Come back soon <3 ", 50);
                cout << RESET << "\n\n";
                this_thread::sleep_for(chrono::milliseconds(1000));
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
