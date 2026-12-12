#include <iostream>
#include <string>
#include "ConsequenceRelation.h"
#include "Console.h"
using namespace std;

ConsequenceRelation::ConsequenceRelation(const string& a, const string& b, int variation) {
    this->personnageA = a;
    this->personnageB = b;
    this->variation = variation;
}

void ConsequenceRelation::appliquer(EtatPartie& etat) const {
    int avant = etat.confianceEntre(this->personnageA, this->personnageB);
    etat.modifierRelation(this->personnageA, this->personnageB, this->variation);
    int apres = etat.confianceEntre(this->personnageA, this->personnageB);

    string lien = this->personnageA + " <-> " + this->personnageB;
    string signe = (apres > 0) ? "+" : "";
    string niveau = Relation::niveauPour(apres) + " (" + signe + to_string(apres) + ")";
    string message;

    if (apres == avant) {
        message = lien + " : " + niveau + ", ne peut plus changer.";
    } else {
        string reaction = (this->variation > 0) ? this->personnageB + " a apprécié. "
                                                : this->personnageB + " s'en souviendra. ";
        string changement = (this->variation > 0) ? "+" + to_string(apres - avant)
                                                  : to_string(apres - avant);
        message = reaction + lien + " : " + changement + " -> " + niveau;
    }

    if (this->variation > 0) Console::couleur(Console::BLANC);
    else Console::couleur(Console::ROUGE);
    Console::ecrire("   >> " + message);
    if (apres == Relation::MAX)
        Console::ecrire("      La confiance entre " + this->personnageA + " et " + this->personnageB
                        + " est AU MAXIMUM (+5).");
    if (apres == Relation::MIN)
        Console::ecrire("      La relation entre " + this->personnageA + " et " + this->personnageB
                        + " est AU PLUS BAS (-5).");
    Console::couleur(Console::NORMAL);
}

string ConsequenceRelation::decrire() const {
    return "";
}
