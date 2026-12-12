#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Scene.h"
using namespace std;

class Chapitre {
    friend class GestionnaireHistoire;
    friend class Jeu;

private:
    int numero;
    string titre;
    string introduction;
    string horaire;
    vector<Scene*> scenes;
    vector<Scene*> scenesAlternatives;

public:
    Chapitre(int, const string&, const string&);
    ~Chapitre();
    Chapitre(const Chapitre&) = delete;
    Chapitre& operator=(const Chapitre&) = delete;

    void ajouterScene(Scene*);
    void ajouterSceneAuChoix(Scene*, Scene*);

    void jouer(EtatPartie&) const;
};
