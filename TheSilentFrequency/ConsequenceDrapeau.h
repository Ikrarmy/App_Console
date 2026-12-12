#pragma once
#include <iostream>
#include <string>
#include "Consequence.h"
using namespace std;

class ConsequenceDrapeau : public Consequence {
private:
    string drapeau;

public:
    ConsequenceDrapeau(const string&);
    void appliquer(EtatPartie&) const override;
    string decrire() const override;
};
