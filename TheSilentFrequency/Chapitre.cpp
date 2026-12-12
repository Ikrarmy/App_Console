#include <iostream>
#include <string>
#include "Chapitre.h"
#include "Console.h"
using namespace std;

Chapitre::Chapitre(int numero, const string& titre, const string& introduction) {
    this->numero = numero;
    this->titre = titre;
    this->introduction = introduction;
    this->horaire = "";
}

Chapitre::~Chapitre() {
    for (Scene* s : this->scenes) delete s;
    for (Scene* s : this->scenesAlternatives) delete s;
}

void Chapitre::ajouterScene(Scene* s) { this->scenes.push_back(s); }

void Chapitre::ajouterSceneAuChoix(Scene* a, Scene* b) {
    a->alternative = b;
    this->scenes.push_back(a);
    this->scenesAlternatives.push_back(b);
}

void Chapitre::jouer(EtatPartie& etat) const {
    Console::titre("CHAPITRE " + to_string(this->numero) + " — " + this->titre);
    etat.commencerChapitre(this->numero, this->titre);
    if (!this->horaire.empty()) {
        Console::couleur(Console::BLANC);
        Console::ecrire(this->horaire + "\n");
        Console::couleur(Console::NORMAL);
    }
    Console::ecrireLent(this->introduction);
    Console::pause();
    etat.quitterLieu();

    for (Scene* s : this->scenes) {
        Scene* aJouer = s;

        Scene* autre = s->alternative;
        if (autre != nullptr) {
            Console::titre("QUI SUIVRE ?");
            Console::ecrire("Le groupe se sépare.\n");
            Console::question("Qui voulez-vous suivre ?", true);
            cout << '\n';
            Scene* options[2] = { s, autre };
            for (int i = 0; i < 2; i++) {
                string nom = options[i]->personnage;
                PersonnageJouable* pj = etat.trouverJouable(nom);
                Console::couleur(Console::couleurPersonnage(nom));
                Console::ecrire("  " + to_string(i + 1) + ". Suivre " + nom
                                + (pj != nullptr ? " — " + pj->role : ""));
                Console::couleur(Console::NORMAL);
                Console::ecrire("     " + options[i]->resume);
                if (options[i]->lieu != nullptr)
                    Console::ecrire("     Lieu : " + options[i]->lieu->nom);
                Console::ecrire("     Ce que les autres pensent de " + nom + " : " + etat.avisDesAutres(nom)
                                + " (en moyenne : " + Relation::niveauPour(etat.calculerConfianceMoyenne(nom)) + ")\n");
            }
            if (Console::lireEntier(1, 2) == 2) aJouer = autre;
            Console::choixEnregistre(true);
            etat.noterDecision("Vous avez suivi " + aJouer->personnage, "Qui suivre ?", aJouer->personnage);
        }

        Personnage* p = etat.trouverPersonnage(aJouer->personnage);
        if (p != nullptr && !p->estVivant()) continue;

        aJouer->jouer(etat);
    }
}
