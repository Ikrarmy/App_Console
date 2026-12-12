#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Consequence.h"
using namespace std;

class ConsequenceSurvie : public Consequence {
private:
    string victime;
    vector<string> dangers;
    vector<string> protections;
    string recitMort;
    string recitSauve;
    string origine;
    string morale;

public:
    ConsequenceSurvie(const string&, const string&, const string&, const string&, const string&);
    void ajouterDanger(const string&);
    void ajouterProtection(const string&);
    void appliquer(EtatPartie&) const override;
    string decrire() const override;
};
