#include <iostream>
#include <string>
#include "Relation.h"
using namespace std;

Relation::Relation(const string& a, const string& b, int valeur) {
    this->personnageA = a;
    this->personnageB = b;
    this->valeur = valeur;
}

bool Relation::concerne(const string& a, const string& b) const {
    return (this->personnageA == a && this->personnageB == b)
        || (this->personnageA == b && this->personnageB == a);
}

void Relation::modifier(int delta) {
    this->valeur += delta;
    if (this->valeur > MAX) this->valeur = MAX;
    if (this->valeur < MIN) this->valeur = MIN;
}

string Relation::niveauPour(int valeur) {
    if (valeur <= -4) return "Hostile";
    if (valeur <= -2) return "Méfiance";
    if (valeur <= 1)  return "Incertaine";
    if (valeur <= 3)  return "Confiance";
    return "Confiance totale";
}

