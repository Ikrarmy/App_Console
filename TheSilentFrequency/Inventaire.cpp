#include <iostream>
#include <string>
#include "Inventaire.h"
#include "Console.h"
using namespace std;

bool Inventaire::ajouter(const Indice& indice) {
    if (this->possede(indice.id)) return false;
    this->indices.push_back(indice);
    return true;
}

bool Inventaire::possede(const string& id) const {
    for (const Indice& i : this->indices)
        if (i.id == id) return true;
    return false;
}

int Inventaire::taille() const { return static_cast<int>(this->indices.size()); }

void Inventaire::afficher() const {
    Console::separateur();
    Console::ecrire("INDICES TROUVÉS (" + to_string(this->indices.size()) + ")\n");
    if (this->indices.empty()) Console::ecrire("  Aucun indice pour l'instant.");
    for (size_t i = 0; i < this->indices.size(); i++)
        this->indices[i].afficherFiche(static_cast<int>(i) + 1);
    Console::separateur();
}

void Inventaire::afficherResume() const {
    Console::separateur();
    Console::ecrire("INDICES TROUVÉS (" + to_string(this->indices.size()) + ")");
    for (size_t i = 0; i < this->indices.size(); i++) {
        Console::couleur(Console::AMBRE);
        Console::ecrire("  " + this->indices[i].description);
        Console::couleur(Console::NORMAL);
    }
    Console::separateur();
}

void Inventaire::vider() { this->indices.clear(); }
