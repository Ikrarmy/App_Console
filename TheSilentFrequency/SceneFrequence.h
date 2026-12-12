#pragma once
#include <iostream>
#include <string>
#include "Scene.h"
using namespace std;

class SceneFrequence : public Scene {
private:
    int essaisMax;
    string texteEchec;
    string drapeauEchec;

public:
    SceneFrequence(const string&, const string&, const string&,
                   int, const string&, const string&);
    void jouer(EtatPartie&) const override;
};
