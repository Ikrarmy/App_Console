#pragma once
#include <iostream>
#include <string>
using namespace std;

namespace Console {
    enum Couleur { NORMAL, ROUGE, VERT, JAUNE, CYAN, MAGENTA, BLEU, GRIS, BLANC, AMBRE, VERT_FONCE };

    void initialiser();
    void choisirVitesse(int);
    void ecrire(const string&);
    void ecrireLent(const string&);
    void titre(const string&);
    void separateur();
    void pause();
    string lireLigne();
    int lireEntier(int, int);
    string lireLigneChrono(int);
    void couleur(Couleur);
    Couleur couleurPersonnage(const string&);
    void son(bool);
    void banniere();
    void question(const string&, bool);
    void choixEnregistre(bool);
}
