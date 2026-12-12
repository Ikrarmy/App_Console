#pragma once
#include <iostream>
#include "EtatPartie.h"
#include "GestionnaireHistoire.h"
using namespace std;

class Jeu {
private:
    EtatPartie etat;
    GestionnaireHistoire histoire;

    void afficherMenu() const;
    void nouvellePartie();
    void presenterPersonnages();
    void afficherPersonnages();
    void afficherAPropos() const;
    void afficherAide() const;
    void afficherBilan();

public:
    void lancer();
};
