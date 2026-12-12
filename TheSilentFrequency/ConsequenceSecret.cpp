#include <iostream>
#include <string>
#include "ConsequenceSecret.h"
using namespace std;

ConsequenceSecret::ConsequenceSecret(const string& personnage) {
    this->personnage = personnage;
}

void ConsequenceSecret::appliquer(EtatPartie& etat) const {
    PersonnageJouable* p = etat.trouverJouable(this->personnage);
    if (p != nullptr) p->revelerSecret();
}

string ConsequenceSecret::decrire() const {
    return "Secret révélé : " + this->personnage + ".";
}
