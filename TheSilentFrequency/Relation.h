#pragma once
#include <iostream>
#include <string>
using namespace std;

class Relation {
    friend class EtatPartie;

private:
    string personnageA;
    string personnageB;
    int valeur;

public:
    static const int MIN = -5;
    static const int MAX = 5;

    Relation(const string&, const string&, int);

    bool concerne(const string&, const string&) const;
    void modifier(int);
    static string niveauPour(int);
};
