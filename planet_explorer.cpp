#include <iostream>
#include <fstream>
#include <string>

#include "planet_data.h"
#include "planet_explorer.h"

using namespace std;

const string RESET = "\033[0m";
const string BOLD = "\033[1m";

string getPlanetColor(int index)
{
    switch (index)
    {
        case 0: return "\033[37m"; // Mercury - Grey
        case 1: return "\033[33m"; // Venus - Yellow
        case 2: return "\033[36m"; // Earth - Cyan
        case 3: return "\033[31m"; // Mars - Red
        case 4: return "\033[35m"; // Jupiter - Purple
        case 5: return "\033[33m"; // Saturn - Gold
        case 6: return "\033[34m"; // Uranus - Blue
        case 7: return "\033[96m"; // Neptune - Light blue
        default: return RESET;
    }
}

// Displays the ASCII artwork of a planet
void displayPlanetASCII(int index)
{
    string filename = "ascii/";

    filename += planets[index].name;
    filename += ".txt";

    // Convert planet name to lowercase
    for (int i = 0; i < filename.length(); i++)
    {
        if (filename[i] >= 'A' && filename[i] <= 'Z')
        {
            filename[i] += 32;
        }
    }

    ifstream file(filename);

    if (!file)
    {
        cout << "Could not open planet artwork!\n";
        return;
    }

    string line;

    string color = getPlanetColor(index);

    while (getline(file, line))
   {
     cout << color << line << RESET << endl;
   }

    file.close();
}

// Displays planet information
void displayPlanet(int index)
{
    string color = getPlanetColor(index);

    cout << "\n";
    cout << color << BOLD;
    cout << "========================================\n";
    cout << "              " << planets[index].name << "\n";
    cout << "========================================\n";
    cout << RESET;

    displayPlanetASCII(index);

    cout << "\n" << color;
    cout << "----------------------------------------\n";
    cout << BOLD << "             PLANET INFORMATION\n";
    cout << "----------------------------------------\n" << RESET;

    cout << "Planet Type: " << planets[index].type << endl;

    cout << "Distance from Sun: "
         << planets[index].distanceFromSun
         << " million km\n";

    cout << "Diameter: "
         << planets[index].diameter << " km\n";

    cout << "Number of Moons: "
         << planets[index].moons << endl;

    cout << "\n" << color;
    cout << planets[index].description << RESET << endl;

    cout << color;
    cout << "========================================\n";
    cout << RESET;
}

// Planet selection menu
void explorePlanet()
{
    int choice;

    do
    {
        cout << "\n========== PLANET EXPLORER ==========\n";

        for (int i = 0; i < 8; i++)
        {
            cout << i + 1 << ". " << planets[i].name << endl;
        }

        cout << "0. Return to Main Menu\n";

        cout << "\nSelect a planet: ";
        cin >> choice;

        if (choice >= 1 && choice <= 8)
        {
            displayPlanet(choice - 1);
        }
        else if (choice != 0)
        {
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);
}
