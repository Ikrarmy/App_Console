#include <iostream>
#include <string>
#include "Indice.h"
#include "Console.h"
using namespace std;

Indice::Indice(const string& id, const string& nom, const string& description, const string& details) {
    this->id = id;
    this->nom = nom;
    this->description = description;
    this->details = details;
    this->trouvePar = "";
    this->lieu = "";
}

void Indice::marquerTrouve(const string& trouvePar, const string& lieu) {
    this->trouvePar = trouvePar;
    this->lieu = lieu;
}

void Indice::afficherFiche(int numero) const {
    Console::couleur(Console::BLANC);
    Console::ecrire("  [" + to_string(numero) + "] " + this->nom);
    Console::couleur(Console::GRIS);
    string origine = "      Trouvé";
    if (!this->trouvePar.empty()) origine += " par " + this->trouvePar;
    if (!this->lieu.empty()) origine += " — " + this->lieu;
    Console::ecrire(origine);
    Console::couleur(Console::AMBRE);
    Console::ecrire("      " + this->description);
    Console::couleur(Console::NORMAL);
    Console::ecrire("      " + this->details);
    cout << '\n';
}
