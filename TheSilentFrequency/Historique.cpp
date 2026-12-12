#include <iostream>
#include <string>
#include "Historique.h"
#include "Console.h"
using namespace std;

Historique::Historique() {
    this->chapitreActuel = 0;
}

void Historique::commencerChapitre(int numero, const string& titre) {
    this->chapitreActuel = numero;
    if (static_cast<int>(this->titresChapitres.size()) < numero)
        this->titresChapitres.resize(numero);
    this->titresChapitres[numero - 1] = titre;
}

void Historique::ajouter(const string& entree, const string& etiquette, const string& valeur) {
    this->entrees.push_back(entree);
    this->chapitres.push_back(this->chapitreActuel);
    this->etiquettes.push_back(etiquette);
    this->valeurs.push_back(valeur);
}

void Historique::afficher() const {
    Console::separateur();
    Console::ecrire("VOS DÉCISIONS");
    int chapitre = -1;
    string ligne;
    for (size_t i = 0; i < this->entrees.size(); i++) {
        bool memeLigne = i > 0 && this->chapitres[i] == this->chapitres[i - 1]
                         && this->etiquettes[i] == this->etiquettes[i - 1];
        if (memeLigne) {
            ligne += ", puis " + this->valeurs[i];
            continue;
        }
        if (!ligne.empty()) Console::ecrire(ligne);
        if (this->chapitres[i] != chapitre) {
            chapitre = this->chapitres[i];
            cout << '\n';
            Console::couleur(Console::BLANC);
            string titre = (chapitre >= 1 && chapitre <= static_cast<int>(this->titresChapitres.size()))
                           ? " — " + this->titresChapitres[chapitre - 1] : "";
            Console::ecrire("  CHAPITRE " + to_string(chapitre) + titre);
            Console::couleur(Console::NORMAL);
        }
        ligne = "    " + this->etiquettes[i] + " : " + this->valeurs[i];
    }
    if (!ligne.empty()) Console::ecrire(ligne);
    Console::separateur();
}

void Historique::vider() {
    this->entrees.clear();
    this->chapitres.clear();
    this->etiquettes.clear();
    this->valeurs.clear();
    this->titresChapitres.clear();
    this->chapitreActuel = 0;
}

int Historique::compterDecisions() const { return static_cast<int>(this->entrees.size()); }

void Historique::afficherDepuis(int debut) const {
    for (size_t i = debut; i < this->entrees.size(); i++)
        Console::ecrire("  - " + this->entrees[i]);
}
