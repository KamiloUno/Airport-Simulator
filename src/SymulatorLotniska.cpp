#include "lotnisko.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>
#include <map>

// Funkcja main inicjuje symulację lotniska, wybiera sposób wprowadzania danych i uruchamia symulację
int main() {
    srand(time(0));
    naglowek();

    Symulacja sim = wybierzOpcje();
    sim.symuluj();
    return 0;
}
