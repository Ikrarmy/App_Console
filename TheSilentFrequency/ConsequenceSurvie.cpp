#include <iostream>
#include <string>
#include "ConsequenceSurvie.h"
#include "Console.h"
using namespace std;

ConsequenceSurvie::ConsequenceSurvie(const string& victime, const string& recitMort,
                                     const string& recitSauve, const string& origine,
                                     const string& morale) {
    this->victime = victime;
    this->recitMort = recitMort;
    this->recitSauve = recitSauve;
    this->origine = origine;
    this->morale = morale;
}

void ConsequenceSurvie::ajouterDanger(const string& drapeau) { this->dangers.push_back(drapeau); }
void ConsequenceSurvie::ajouterProtection(const string& drapeau) { this->protections.push_back(drapeau); }

void ConsequenceSurvie::appliquer(EtatPartie& etat) const {
    Personnage* p = etat.trouverPersonnage(this->victime);
    if (p == nullptr || !p->estVivant()) return;

    bool enDanger = false;
    for (const string& d : this->dangers)
        if (etat.aDrapeau(d)) enDanger = true;
    if (!enDanger) return;

    bool protege = false;
    for (const string& pr : this->protections)
        if (etat.aDrapeau(pr)) protege = true;

    cout << '\n';
    if (protege) {
        Console::ecrireLent(this->recitSauve);
        etat.ajouterEcho(Echo(this->victime + " a frôlé la mort", this->origine, this->recitSauve, false));
    } else {
        p->mourir();
        etat.ajouterDrapeau("mort_" + this->victime);
        Console::couleur(Console::ROUGE);
        Console::son(true);
        Console::ecrireLent(this->recitMort);
        Console::ecrire("\n   >> " + this->victime + " est " + p->accorder("mort.", "morte."));
        Console::couleur(Console::NORMAL);
        etat.ajouterEcho(Echo(this->victime + " est " + p->accorder("mort", "morte"),
                              this->origine, this->recitMort, true, this->morale));
    }
}

string ConsequenceSurvie::decrire() const {
    return "";
}
