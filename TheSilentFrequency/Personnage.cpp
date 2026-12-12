#include <iostream>
#include <string>
#include "Personnage.h"
#include "Console.h"
using namespace std;

Personnage::Personnage(const string& nom, const string& description, bool feminin) {
    this->nom = nom;
    this->description = description;
    this->vivant = true;
    this->feminin = feminin;
}

bool Personnage::porteLeNom(const string& n) const { return this->nom == n; }
bool Personnage::estVivant() const { return this->vivant; }
void Personnage::mourir() { this->vivant = false; }
bool Personnage::estJouable() const { return false; }

string Personnage::accorder(const string& masculin, const string& feminin) const {
    return this->feminin ? feminin : masculin;
}

void Personnage::afficherProfil() const {
    Console::couleur(Console::couleurPersonnage(this->nom));
    Console::ecrire(this->nom);
    Console::couleur(Console::NORMAL);
    Console::ecrire("  " + this->description);
}
