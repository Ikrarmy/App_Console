#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include "Scene.h"
#include "Console.h"
using namespace std;

Scene::Scene(const string& titre, const string& personnage, const string& texte) {
    this->titre = titre;
    this->personnage = personnage;
    this->texte = texte;
    this->alternative = nullptr;
    this->delai = 0;
    this->choixParDefaut = 1;
    this->lieu = nullptr;
    this->decisif = false;
    this->exploration = false;
    this->heure = "";
}

Scene::~Scene() {
    for (Choix* c : this->choix)
        delete c;
}

void Scene::ajouterVariante(const string& drapeau, const string& texte) {
    this->drapeauxVariantes.push_back(drapeau);
    this->textesVariantes.push_back(texte);
}

void Scene::ajouterChoix(Choix* c) { this->choix.push_back(c); }
string Scene::etiquetteCourte() const {
    size_t tiret = this->titre.find(" — ");
    string court = (tiret == string::npos) ? this->titre : this->titre.substr(0, tiret);
    return court + " (" + this->personnage + ")";
}

void Scene::entrerDansLieu(EtatPartie& etat) const {
    etat.incarner(this->personnage);
    if (this->lieu == nullptr || etat.estDansLieu(this->lieu)) return;
    etat.entrerDans(this->lieu);

    if (!etat.aDecouvert(this->lieu)) {
        etat.ajouterLieuDecouvert(this->lieu);
        Console::couleur(Console::BLANC);
        Console::ecrire(">>> NOUVEAU LIEU DÉBLOQUÉ : " + this->lieu->nom + " <<<");
        Console::couleur(Console::NORMAL);
        this->lieu->afficherPlan();
    } else {
        Console::couleur(Console::GRIS);
        Console::ecrire("Lieu : " + this->lieu->nom + "   (tapez L pour revoir les plans)\n");
        Console::couleur(Console::NORMAL);
    }
}

void Scene::presenterScene(EtatPartie& etat) const {
    if (!this->heure.empty()) {
        Console::couleur(Console::GRIS);
        Console::ecrire("Heure : " + this->heure);
        Console::couleur(Console::NORMAL);
    }
    this->entrerDansLieu(etat);
    Console::couleur(Console::couleurPersonnage(this->personnage));
    Console::ecrire("[ Vous incarnez : " + this->personnage + " ]");
    PersonnageJouable* pj = etat.trouverJouable(this->personnage);
    if (pj != nullptr && !etat.aDrapeau("incarne_" + this->personnage)) {
        etat.ajouterDrapeau("incarne_" + this->personnage);
        pj->afficherResume();
    }
    Console::couleur(Console::NORMAL);
    cout << '\n';
}

void Scene::afficherQuestion(const vector<Choix*>& proposes, bool continuerPossible) const {
    cout << '\n';
    Console::separateur();
    if (continuerPossible) Console::question("Que doit faire " + this->personnage + " maintenant ?", this->decisif);
    else Console::question("Que doit faire " + this->personnage + " ?", this->decisif);
    if (this->exploration) {
        Console::couleur(Console::GRIS);
        Console::ecrire("  (Ici, vous pouvez faire plusieurs choses avant de continuer... mais pas tout.)");
        Console::couleur(Console::NORMAL);
    }
    for (size_t i = 0; i < proposes.size(); i++)
        Console::ecrire("  " + to_string(i + 1) + ". " + proposes[i]->texte);
    if (continuerPossible)
        Console::ecrire("  " + to_string(proposes.size() + 1) + ". Continuer l'histoire.");
    Console::ecrire("  (I = indices, R = relations, P = personnages, L = plans des lieux)");
}

int Scene::lireDecision(EtatPartie& etat, const vector<Choix*>& proposes, bool continuerPossible, int secondes) const {
    int nombre = static_cast<int>(proposes.size()) + (continuerPossible ? 1 : 0);
    chrono::steady_clock::time_point debut = chrono::steady_clock::now();
    while (true) {
        string saisie;
        if (secondes > 0) {
            int ecoulees = static_cast<int>(chrono::duration_cast<chrono::seconds>(
                chrono::steady_clock::now() - debut).count());
            if (ecoulees >= secondes) return -1;
            saisie = Console::lireLigneChrono(secondes - ecoulees);
            if (saisie == "#temps") return -1;
        } else {
            cout << "> ";
            saisie = Console::lireLigne();
        }
        bool info = true;
        if (saisie == "i") etat.afficherIndices();
        else if (saisie == "r") etat.afficherRelationsActuelles();
        else if (saisie == "p") etat.afficherPersonnages();
        else if (saisie == "l") etat.afficherLieux();
        else info = false;

        if (info) {
            this->afficherQuestion(proposes, continuerPossible);
            continue;
        }
        if (saisie.size() == 1 && saisie[0] >= '1' && saisie[0] <= '9' && saisie[0] - '0' <= nombre) {
            int numero = saisie[0] - '0';
            if (continuerPossible && numero == nombre) return 0;
            return numero;
        }
        cout << "Choix invalide.\n";
    }
}

void Scene::jouer(EtatPartie& etat) const {
    Console::titre(this->titre);
    this->presenterScene(etat);
    Console::ecrireLent(this->texte);

    for (size_t i = 0; i < this->drapeauxVariantes.size(); i++)
        if (etat.aDrapeau(this->drapeauxVariantes[i])) {
            cout << '\n';
            Console::ecrireLent(this->textesVariantes[i]);
        }

    if (this->choix.empty()) {
        Console::pause();
        return;
    }

    vector<Choix*> faits;
    bool premierTour = true;
    while (true) {
        vector<Choix*> proposes;
        for (Choix* c : this->choix) {
            if (!c->estDisponible(etat)) continue;
            bool exclu = false;
            for (Choix* f : faits)
                if (f == c || c->exclut(f)) exclu = true;
            if (!exclu) proposes.push_back(c);
        }
        if (proposes.empty()) break;
        bool continuerPossible = !premierTour;

        this->afficherQuestion(proposes, continuerPossible);
        if (premierTour && this->delai > 0) {
            Console::couleur(Console::ROUGE);
            Console::ecrire("  VITE ! Vous avez " + to_string(this->delai) + " secondes pour décider. Le compteur tourne.");
            Console::couleur(Console::NORMAL);
            Console::son(false);
        }

        int numero = this->lireDecision(etat, proposes, continuerPossible, premierTour ? this->delai : 0);
        if (numero == 0) break;

        string valeur = "choix " + to_string(numero);
        Choix* choisi = nullptr;
        if (numero == -1) {
            choisi = this->choix[this->choixParDefaut - 1];
            for (size_t i = 0; i < proposes.size(); i++)
                if (proposes[i] == choisi) valeur = "choix " + to_string(i + 1);
            valeur += " (temps écoulé)";
            cout << '\n';
            Console::couleur(Console::ROUGE);
            Console::ecrire("TROP TARD ! " + this->personnage + " n'a pas eu le temps de choisir...");
            Console::couleur(Console::NORMAL);
        } else {
            choisi = proposes[numero - 1];
        }
        cout << '\n';

        Console::choixEnregistre(this->decisif);
        etat.noterDecision(this->titre + " (" + this->personnage + ") : " + choisi->texte,
                           this->etiquetteCourte(), valeur);
        choisi->appliquer(etat);
        Console::pause();

        faits.push_back(choisi);
        premierTour = false;
        if (!this->exploration) break;
    }
}
