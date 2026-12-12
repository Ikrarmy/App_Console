#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Consequence.h"
using namespace std;

class Choix {
    friend class Scene;
    friend class GestionnaireHistoire;

private:
    string texte;
    string resultat;
    string drapeauRequis;
    string groupe;
    vector<Consequence*> consequences;

public:
    Choix(const string&, const string&, const string& = "");
    ~Choix();
    Choix(const Choix&) = delete;
    Choix& operator=(const Choix&) = delete;

    void ajouterConsequence(Consequence*);
    bool estDisponible(const EtatPartie&) const;
    void appliquer(EtatPartie&) const;
    bool exclut(const Choix*) const;
};
