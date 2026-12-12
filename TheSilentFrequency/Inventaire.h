#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Indice.h"
using namespace std;

class Inventaire {
private:
    vector<Indice> indices;

public:
    bool ajouter(const Indice&);
    bool possede(const string&) const;
    int taille() const;
    void afficher() const;
    void afficherResume() const;
    void vider();
};
