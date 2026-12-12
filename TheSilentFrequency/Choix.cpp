#include <iostream>
#include <string>
#include "Choix.h"
#include "Console.h"
using namespace std;

Choix::Choix(const string& texte, const string& resultat, const string& drapeauRequis) {
    this->texte = texte;
    this->resultat = resultat;
    this->drapeauRequis = drapeauRequis;
    this->groupe = "";
}

Choix::~Choix() {
    for (Consequence* c : this->consequences)
        delete c;
}

void Choix::ajouterConsequence(Consequence* c) { this->consequences.push_back(c); }

bool Choix::estDisponible(const EtatPartie& etat) const {
    return this->drapeauRequis.empty() || etat.aDrapeau(this->drapeauRequis);
}

void Choix::appliquer(EtatPartie& etat) const {
    Console::ecrireLent(this->resultat);
    cout << '\n';
    for (Consequence* c : this->consequences) {
        c->appliquer(etat);
        string message = c->decrire();
        if (!message.empty()) {
            Console::couleur(Console::AMBRE);
            Console::ecrire("   >> " + message);
            Console::couleur(Console::NORMAL);
        }
    }
}

bool Choix::exclut(const Choix* autre) const {
    return !this->groupe.empty() && this->groupe == autre->groupe;
}
