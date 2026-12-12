#pragma once
#include <iostream>
#include <string>
#include "Personnage.h"
using namespace std;

class PersonnageJouable : public Personnage {
    friend class Jeu;
    friend class Chapitre;

private:
    string role;
    string motivation;
    string secret;
    string secretDetails;
    string faiblesse;
    bool secretRevele;

public:
    PersonnageJouable(const string&, bool, const string&, const string&,
                      const string&, const string&, const string&, const string&);

    bool estSecretRevele() const;
    void revelerSecret();

    bool estJouable() const override;
    void afficherProfil() const override;
    void afficherResume() const;
};
