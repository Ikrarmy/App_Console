#include <iostream>
#include <string>
#include "SceneCode.h"
#include "Console.h"
using namespace std;

SceneCode::SceneCode(const string& titre, const string& personnage, const string& texte,
                     const string& code, const string& enigme, const string& aide,
                     int essaisMax, const string& texteEchec, const string& drapeauEchec)
    : Scene(titre, personnage, texte) {
    this->code = code;
    this->enigme = enigme;
    this->aide = aide;
    this->essaisMax = essaisMax;
    this->texteEchec = texteEchec;
    this->drapeauEchec = drapeauEchec;
}

void SceneCode::ajouterIndiceAide(const string& idIndice) { this->indicesAide.push_back(idIndice); }

string SceneCode::comparer(const string& essai) const {
    string resultat(this->code.size(), 'A');
    string restants;
    for (size_t i = 0; i < this->code.size(); i++) {
        if (essai[i] == this->code[i]) resultat[i] = 'B';
        else restants += this->code[i];
    }
    for (size_t i = 0; i < this->code.size(); i++) {
        if (resultat[i] == 'B') continue;
        size_t position = restants.find(essai[i]);
        if (position != string::npos) {
            resultat[i] = 'M';
            restants.erase(position, 1);
        }
    }
    return resultat;
}

void SceneCode::afficherEssai(int numero, const string& essai) const {
    string resultat = this->comparer(essai);
    cout << "  " << numero << ".  ";
    for (char c : essai) cout << c << "  ";
    cout << '\n' << "      ";
    for (char r : resultat) {
        if (r == 'B') Console::couleur(Console::VERT_FONCE);
        else if (r == 'M') Console::couleur(Console::AMBRE);
        else Console::couleur(Console::ROUGE);
        cout << "●  ";
    }
    Console::couleur(Console::NORMAL);
    cout << '\n';
}

void SceneCode::jouer(EtatPartie& etat) const {
    Console::titre("ÉNIGME — LE COFFRET");
    this->presenterScene(etat);
    Console::ecrire(this->enigme + "\n");

    for (const string& id : this->indicesAide)
        if (etat.possedeIndice(id)) {
            Console::couleur(Console::AMBRE);
            Console::ecrire("   >> Un de vos indices vous revient : " + this->aide + "\n");
            Console::couleur(Console::NORMAL);
            break;
        }

    Console::ecrire("Comment jouer : tapez 4 chiffres. Sous chaque chiffre, un voyant s'allume :");
    cout << "  ";
    Console::couleur(Console::VERT_FONCE);
    cout << "●";
    Console::couleur(Console::NORMAL);
    cout << " vert  = bon chiffre, à la bonne place\n  ";
    Console::couleur(Console::AMBRE);
    cout << "●";
    Console::couleur(Console::NORMAL);
    cout << " ambre = ce chiffre est dans le code, mais pas à cette place\n  ";
    Console::couleur(Console::ROUGE);
    cout << "●";
    Console::couleur(Console::NORMAL);
    cout << " rouge = ce chiffre n'est pas dans le code\n";
    Console::ecrire("Vous avez " + to_string(this->essaisMax) + " essais.\n");

    vector<string> essais;
    int essai = 1;
    while (essai <= this->essaisMax) {
        cout << "Code (essai " << essai << "/" << this->essaisMax << ") > ";
        string saisie = Console::lireLigne();
        string chiffres;
        for (char c : saisie)
            if (c >= '0' && c <= '9') chiffres += c;
        if (chiffres.size() != this->code.size()) {
            Console::ecrire("  Il faut exactement " + to_string(this->code.size()) + " chiffres.");
            continue;
        }

        essais.push_back(chiffres);

        if (chiffres == this->code) {
            this->afficherEssai(essai, chiffres);
            cout << '\n';
            Console::couleur(Console::BLANC);
            Console::ecrire("Clic. Le coffret s'ouvre.");
            Console::couleur(Console::NORMAL);
            etat.noterDecision(this->titre + " (" + this->personnage + ") : coffret ouvert",
                               this->etiquetteCourte(), "coffret ouvert en " + to_string(essai) + " essai(s)");
            Console::pause();
            Scene::jouer(etat);
            return;
        }

        Console::separateur();
        for (size_t i = 0; i < essais.size(); i++)
            this->afficherEssai(static_cast<int>(i) + 1, essais[i]);
        Console::separateur();
        essai++;
    }

    Console::couleur(Console::ROUGE);
    Console::ecrire("\nLe mécanisme se bloque définitivement. Le code était " + this->code + ".");
    Console::couleur(Console::NORMAL);
    Console::ecrireLent(this->texteEchec);
    etat.ajouterDrapeau(this->drapeauEchec);
    etat.noterDecision(this->titre + " (" + this->personnage + ") : coffret resté fermé",
                       this->etiquetteCourte(), "coffret resté fermé");
    Console::pause();
}
