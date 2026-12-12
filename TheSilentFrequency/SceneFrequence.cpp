#include <iostream>
#include <string>
#include <cstdlib>
#include "SceneFrequence.h"
#include "Console.h"
using namespace std;

SceneFrequence::SceneFrequence(const string& titre, const string& personnage, const string& texte,
                               int essaisMax, const string& texteEchec, const string& drapeauEchec)
    : Scene(titre, personnage, texte) {
    this->essaisMax = essaisMax;
    this->texteEchec = texteEchec;
    this->drapeauEchec = drapeauEchec;
}

void SceneFrequence::jouer(EtatPartie& etat) const {
    Console::titre("ÉNIGME — RÉGLAGE DE LA FRÉQUENCE");
    this->presenterScene(etat);
    Console::ecrire("Un grésillement, quelque part entre les canaux 1 et 100. " + this->personnage
                    + " tourne le bouton du récepteur. Trouvez le bon canal en "
                    + to_string(this->essaisMax) + " essais maximum.\n");

    int secret = rand() % 100 + 1;
    for (int essai = 1; essai <= this->essaisMax; essai++) {
        cout << "Essai " << essai << "/" << this->essaisMax << " — canal ";
        int canal = Console::lireEntier(1, 100);
        if (canal == secret) {
            Console::couleur(Console::BLANC);
            Console::ecrire("Le grésillement s'ouvre sur une voix. Signal trouvé !");
            etat.noterDecision(this->titre + " (" + this->personnage + ") : fréquence trouvée",
                               this->etiquetteCourte(), "fréquence trouvée en " + to_string(essai) + " essai(s)");
            Console::couleur(Console::NORMAL);
            Console::pause();
            Scene::jouer(etat);
            return;
        }
        if (canal < secret) Console::ecrire("  Le signal se renforce plus haut...");
        else Console::ecrire("  Le signal se renforce plus bas...");
    }

    Console::couleur(Console::ROUGE);
    Console::ecrire("\nLe signal s'évanouit. Le canal était le " + to_string(secret) + ".");
    Console::couleur(Console::NORMAL);
    Console::ecrireLent(this->texteEchec);
    etat.ajouterDrapeau(this->drapeauEchec);
    etat.noterDecision(this->titre + " (" + this->personnage + ") : énigme ratée",
                       this->etiquetteCourte(), "fréquence non trouvée");
    Console::pause();
}
