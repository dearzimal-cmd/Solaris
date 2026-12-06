#include <iostream>
#include <fstream>
#include <string>

#include "planet_data.h"
#include "planet_explorer.h"

using namespace std;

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

    while (getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}

// Displays planet information
void displayPlanet(int index)
{
    cout << "\n====================================\n";
    cout << "          " << planets[index].name << "\n";
    cout << "====================================\n\n";

    displayPlanetASCII(index);

    cout << "\n------------------------------------\n";
    cout << "Planet Type: " << planets[index].type << endl;
    cout << "Distance from Sun: "
         << planets[index].distanceFromSun << " million km\n";

    cout << "Diameter: " << planets[index].diameter << " km\n";
    cout << "Number of Moons: " << planets[index].moons << endl;

    cout << "\n" << planets[index].description << endl;

    cout << "====================================\n";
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
