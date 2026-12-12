#pragma once
#include <iostream>
#include <string>
using namespace std;

class Lieu {
    friend class GestionnaireHistoire;
    friend class EtatPartie;
    friend class Scene;
    friend class Chapitre;

private:
    string id;
    string nom;
    string plan;

public:
    Lieu(const string&, const string&, const string&);
    void afficherPlan() const;
};
