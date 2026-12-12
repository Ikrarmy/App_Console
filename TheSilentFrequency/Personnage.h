#pragma once
#include <iostream>
#include <string>
using namespace std;

class Personnage {
    friend class Jeu;
    friend class GestionnaireHistoire;

protected:
    string nom;
    string description;
    bool vivant;
    bool feminin;

public:
    Personnage(const string&, const string&, bool);
    virtual ~Personnage() = default;

    bool porteLeNom(const string&) const;
    bool estVivant() const;
    void mourir();
    string accorder(const string&, const string&) const;

    virtual bool estJouable() const;
    virtual void afficherProfil() const;
};
