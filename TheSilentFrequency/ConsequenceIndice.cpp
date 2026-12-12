#include <iostream>
#include <string>
#include "ConsequenceIndice.h"
using namespace std;

ConsequenceIndice::ConsequenceIndice(const Indice& indice) : indice(indice) {}

void ConsequenceIndice::appliquer(EtatPartie& etat) const {
    etat.ajouterIndice(this->indice);
}

string ConsequenceIndice::decrire() const {
    return "Indice obtenu : " + this->indice.nom + ".";
}
