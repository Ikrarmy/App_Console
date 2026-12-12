#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Scene.h"
using namespace std;

class SceneCode : public Scene {
private:
    string code;
    string enigme;
    vector<string> indicesAide;
    string aide;
    int essaisMax;
    string texteEchec;
    string drapeauEchec;

public:
    SceneCode(const string&, const string&, const string&,
              const string&, const string&, const string&,
              int, const string&, const string&);
    void ajouterIndiceAide(const string&);
    void jouer(EtatPartie&) const override;

private:
    string comparer(const string&) const;
    void afficherEssai(int, const string&) const;
};
