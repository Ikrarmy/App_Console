#pragma once
#include <iostream>
#include <string>
#include "Consequence.h"
using namespace std;

class ConsequenceSecret : public Consequence {
private:
    string personnage;

public:
    ConsequenceSecret(const string&);
    void appliquer(EtatPartie&) const override;
    string decrire() const override;
};
