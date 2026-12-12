#pragma once
#include <iostream>
#include <string>
using namespace std;

class Indice {
    friend class Inventaire;
    friend class ConsequenceIndice;

private:
    string id;
    string nom;
    string description;
    string details;
    string trouvePar;
    string lieu;

public:
    Indice(const string&, const string&, const string&, const string&);
    void marquerTrouve(const string&, const string&);
    void afficherFiche(int) const;
};
