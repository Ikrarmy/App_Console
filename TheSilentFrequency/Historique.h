#pragma once
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Historique {
private:
    vector<string> entrees;
    vector<int> chapitres;
    vector<string> etiquettes;
    vector<string> valeurs;
    vector<string> titresChapitres;
    int chapitreActuel;

public:
    Historique();
    void commencerChapitre(int, const string&);
    void ajouter(const string&, const string&, const string&);
    void afficher() const;
    void vider();
    int compterDecisions() const;
    void afficherDepuis(int) const;
};
