#include <iostream>
#include <string>
#include "PersonnageJouable.h"
#include "Console.h"
using namespace std;

PersonnageJouable::PersonnageJouable(const string& nom, bool feminin, const string& role,
                                     const string& description, const string& motivation,
                                     const string& secret, const string& faiblesse,
                                     const string& secretDetails)
    : Personnage(nom, description, feminin) {
    this->role = role;
    this->motivation = motivation;
    this->secret = secret;
    this->faiblesse = faiblesse;
    this->secretDetails = secretDetails;
    this->secretRevele = false;
}

bool PersonnageJouable::estSecretRevele() const { return this->secretRevele; }
void PersonnageJouable::revelerSecret() { this->secretRevele = true; }
bool PersonnageJouable::estJouable() const { return true; }

void PersonnageJouable::afficherProfil() const {
    Console::couleur(Console::couleurPersonnage(this->nom));
    cout << this->nom << " — " << this->role;
    Console::couleur(Console::NORMAL);
    Console::ecrire(this->vivant ? "" : this->accorder("  [DÉCÉDÉ]", "  [DÉCÉDÉE]"));
    Console::ecrire("  " + this->description);
    Console::ecrire("  Motivation : " + this->motivation);
    Console::ecrire("  Faiblesse : " + this->faiblesse);
    if (!this->secretRevele) {
        Console::ecrire("  Secret : ???");
        return;
    }
    Console::couleur(Console::AMBRE);
    Console::ecrire("  Secret révélé : " + this->secret);
    Console::couleur(Console::NORMAL);
    Console::ecrire("  " + this->secretDetails);
}

void PersonnageJouable::afficherResume() const {
    Console::ecrire("  " + this->role + " — " + this->description);
    Console::ecrire("  " + this->accorder("Il", "Elle") + " cherche à : " + this->motivation);
}
