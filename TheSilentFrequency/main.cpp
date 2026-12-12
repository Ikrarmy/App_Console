#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Console.h"
#include "Jeu.h"
using namespace std;

int main(int argc, char* argv[]) {
    Console::initialiser();
    srand(static_cast<unsigned int>(time(nullptr)));

    if (argc > 1 && string(argv[1]) == "--rapide")
        Console::choisirVitesse(0);

    Jeu jeu;
    jeu.lancer();
    return 0;
}
