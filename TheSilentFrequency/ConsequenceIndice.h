#pragma once
#include <iostream>
#include <string>
#include "Consequence.h"
#include "Indice.h"
using namespace std;

class ConsequenceIndice : public Consequence {
private:
    Indice indice;

public:
    ConsequenceIndice(const Indice&);
    void appliquer(EtatPartie&) const override;
    string decrire() const override;
};
