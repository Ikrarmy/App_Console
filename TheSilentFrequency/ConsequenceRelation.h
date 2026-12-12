#pragma once
#include <iostream>
#include <string>
#include "Consequence.h"
using namespace std;

class ConsequenceRelation : public Consequence {
private:
    string personnageA;
    string personnageB;
    int variation;

public:
    ConsequenceRelation(const string&, const string&, int);
    void appliquer(EtatPartie&) const override;
    string decrire() const override;
};
