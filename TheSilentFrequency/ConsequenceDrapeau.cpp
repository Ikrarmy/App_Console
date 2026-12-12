#include <iostream>
#include <string>
#include "ConsequenceDrapeau.h"
using namespace std;

ConsequenceDrapeau::ConsequenceDrapeau(const string& drapeau) {
    this->drapeau = drapeau;
}

void ConsequenceDrapeau::appliquer(EtatPartie& etat) const {
    etat.ajouterDrapeau(this->drapeau);
}

string ConsequenceDrapeau::decrire() const {
    return "";
}
