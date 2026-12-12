#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Choix.h"
using namespace std;

class Scene {
    friend class GestionnaireHistoire;
    friend class Chapitre;

protected:
    string titre;
    string personnage;
    string texte;
    vector<string> drapeauxVariantes;
    vector<string> textesVariantes;
    vector<Choix*> choix;
    Scene* alternative;
    string resume;
    int delai;
    int choixParDefaut;
    Lieu* lieu;
    bool decisif;
    bool exploration;
    string heure;

private:
    void afficherQuestion(const vector<Choix*>&, bool) const;
    int lireDecision(EtatPartie&, const vector<Choix*>&, bool, int) const;

protected:
    void entrerDansLieu(EtatPartie&) const;
    void presenterScene(EtatPartie&) const;
    string etiquetteCourte() const;

public:
    Scene(const string&, const string&, const string&);
    virtual ~Scene();
    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;

    void ajouterVariante(const string&, const string&);
    void ajouterChoix(Choix*);

    virtual void jouer(EtatPartie&) const;
};
