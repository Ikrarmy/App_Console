#pragma once
#include <iostream>
#include <vector>
#include "Chapitre.h"
#include "Lieu.h"
using namespace std;

class GestionnaireHistoire {
    friend class Jeu;

private:
    vector<Chapitre*> chapitres;
    vector<Lieu*> lieux;
    static const int NOMBRE_INDICES = 15;

    void creerLieux();
    Lieu* trouverLieu(const string&) const;

    Chapitre* creerChapitre1();
    Chapitre* creerChapitre2();
    Chapitre* creerChapitre3();
    Chapitre* creerChapitre4();
    Chapitre* creerChapitre5();

    void conclureChapitre1(EtatPartie&) const;
    void conclureChapitre3(EtatPartie&) const;
    void conclureChapitre4(EtatPartie&) const;
    void conclureChapitre5(EtatPartie&) const;

public:
    GestionnaireHistoire();
    ~GestionnaireHistoire();
    GestionnaireHistoire(const GestionnaireHistoire&) = delete;
    GestionnaireHistoire& operator=(const GestionnaireHistoire&) = delete;

    void creerPersonnages(EtatPartie&) const;
    void conclureChapitre(int, EtatPartie&) const;
    void raconterPrologue() const;
    void resumerChapitre(int, EtatPartie&, int) const;
    void raconterEpilogue(EtatPartie&) const;
    void annoncerFin(const EtatPartie&) const;
    void dernierEcho(EtatPartie&) const;
};
