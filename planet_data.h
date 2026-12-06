#ifndef PLANET_DATA_H
#define PLANET_DATA_H

#include <string>
using namespace std;

struct Planet
{
    string name;
    string type;
    double distanceFromSun;
    double diameter;
    int moons;
    string description;
};

Planet planets[8] =
{
    {"Mercury", "Terrestrial", 57.9, 4879, 0,
     "The smallest planet and closest to the Sun."},

    {"Venus", "Terrestrial", 108.2, 12104, 0,
     "The hottest planet in our solar system."},

    {"Earth", "Terrestrial", 149.6, 12742, 1,
     "Our home planet, the only known world with life."},

    {"Mars", "Terrestrial", 227.9, 6779, 2,
     "Known as the Red Planet."},

    {"Jupiter", "Gas Giant", 778.6, 139820, 95,
     "The largest planet in our solar system."},

    {"Saturn", "Gas Giant", 1433.5, 116460, 146,
     "Famous for its spectacular ring system."},

    {"Uranus", "Ice Giant", 2872.5, 50724, 28,
     "An ice giant that rotates on its side."},

    {"Neptune", "Ice Giant", 4495.1, 49244, 16,
     "A distant, cold planet with powerful winds."}
};

#endif
