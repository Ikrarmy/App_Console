#include <iostream>
#include <string>
#include "Lieu.h"
#include "Console.h"
using namespace std;

Lieu::Lieu(const string& id, const string& nom, const string& plan) {
    this->id = id;
    this->nom = nom;
    this->plan = plan;
}

void Lieu::afficherPlan() const {
    Console::couleur(Console::BLANC);
    cout << "\n   PLAN — " << this->nom << "\n";
    Console::couleur(Console::NORMAL);
    cout << this->plan << "\n";
    Console::couleur(Console::NORMAL);
}
