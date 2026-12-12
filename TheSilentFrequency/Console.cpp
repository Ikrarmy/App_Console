#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <conio.h>
#include <io.h>
#endif
#include <iostream>
#include <string>
#include <sstream>
#include <thread>
#include <chrono>
#include <cctype>
#include <cstdlib>
#include "Console.h"
using namespace std;

namespace {
    int vitesse = 12;
    const size_t LARGEUR = 78;

    size_t longueurVisible(const string& s) {
        size_t n = 0;
        for (unsigned char c : s)
            if ((c & 0xC0) != 0x80) n++;
        return n;
    }

    string formater(const string& texte) {
        string resultat;
        istringstream lignes(texte);
        string ligne;
        bool premiere = true;
        while (getline(lignes, ligne)) {
            if (!premiere) resultat += '\n';
            premiere = false;
            size_t nbEspaces = ligne.find_first_not_of(' ');
            if (nbEspaces == string::npos) nbEspaces = 0;
            string indentation(nbEspaces, ' ');
            istringstream mots(ligne);
            string mot, courante = indentation;
            while (mots >> mot) {
                if (courante.size() > indentation.size()
                    && longueurVisible(courante) + 1 + longueurVisible(mot) > LARGEUR) {
                    resultat += courante + '\n';
                    courante = indentation.empty() ? "" : indentation + "  ";
                }
                if (!courante.empty() && courante.size() > indentation.size() && courante.back() != ' ') courante += ' ';
                courante += mot;
            }
            resultat += courante;
        }
        return resultat;
    }
}

namespace Console {
    void initialiser() {
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
#endif
    }

    void choisirVitesse(int ms) { vitesse = ms; }

    void ecrire(const string& texte) {
        cout << formater(texte) << endl;
    }

    void ecrireLent(const string& texte) {
        if (vitesse <= 0) { ecrire(texte); return; }
        string f = formater(texte);
        for (size_t i = 0; i < f.size();) {
#ifdef _WIN32
            if (_kbhit() && _getch() == ' ') {
                cout << f.substr(i) << endl;
                return;
            }
#endif
            size_t taille = 1;
            unsigned char c = f[i];
            if (c >= 0xF0) taille = 4; else if (c >= 0xE0) taille = 3; else if (c >= 0xC0) taille = 2;
            cout << f.substr(i, taille) << flush;
            i += taille;
            this_thread::sleep_for(chrono::milliseconds(vitesse));
        }
        cout << endl;
    }

    void titre(const string& texte) {
        string ligne(LARGEUR, '=');
        couleur(GRIS);
        cout << '\n' << ligne << '\n';
        couleur(NORMAL);
        size_t marge = (LARGEUR > longueurVisible(texte)) ? (LARGEUR - longueurVisible(texte)) / 2 : 0;
        cout << string(marge, ' ') << texte << '\n';
        couleur(GRIS);
        cout << ligne << "\n\n";
        couleur(NORMAL);
    }

    void separateur() {
        cout << string(LARGEUR, '-') << '\n';
    }

    void pause() {
        cout << "\n   [Appuyez sur Entrée pour continuer]";
        string tmp;
        getline(cin, tmp);
        cout << '\n';
    }

    string lireLigne() {
        string s;
        if (!getline(cin, s)) {
            cout << "\nFin de l'entrée. Au revoir.\n";
            exit(0);
        }
        size_t debut = s.find_first_not_of(" \t\r\n");
        size_t fin = s.find_last_not_of(" \t\r\n");
        if (debut == string::npos) return "";
        s = s.substr(debut, fin - debut + 1);
        for (char& c : s) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        return s;
    }

    string lireLigneChrono(int secondes) {
#ifdef _WIN32
        if (_isatty(_fileno(stdin))) {
            chrono::steady_clock::time_point fin = chrono::steady_clock::now() + chrono::seconds(secondes);
            string saisie;
            int dernierAffiche = -1;
            bool aRedessiner = true;
            while (true) {
                int restant = static_cast<int>((chrono::duration_cast<chrono::milliseconds>(
                    fin - chrono::steady_clock::now()).count() + 999) / 1000);
                if (restant <= 0) {
                    cout << '\n';
                    return "#temps";
                }
                if (restant != dernierAffiche || aRedessiner) {
                    if (restant != dernierAffiche && restant <= 3) son(false);
                    cout << '\r';
                    couleur(restant <= 3 ? ROUGE : BLANC);
                    cout << "[ " << (restant < 10 ? " " : "") << restant << " s ]";
                    couleur(NORMAL);
                    cout << " > " << saisie << "  \b\b" << flush;
                    dernierAffiche = restant;
                    aRedessiner = false;
                }
                if (_kbhit()) {
                    int touche = _getch();
                    if (touche == '\r') {
                        cout << '\n';
                        break;
                    }
                    if (touche == '\b') {
                        if (!saisie.empty()) saisie.pop_back();
                    } else if (touche == 0 || touche == 224) {
                        _getch();
                    } else if (touche >= 32 && touche < 127 && saisie.size() < 10) {
                        saisie += static_cast<char>(touche);
                    }
                    aRedessiner = true;
                } else {
                    this_thread::sleep_for(chrono::milliseconds(50));
                }
            }
            size_t debut = saisie.find_first_not_of(' ');
            if (debut == string::npos) return "";
            saisie = saisie.substr(debut, saisie.find_last_not_of(' ') - debut + 1);
            for (char& c : saisie) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
            return saisie;
        }
#endif
        cout << "[ " << secondes << " s ] > ";
        return lireLigne();
    }

    int lireEntier(int min, int max) {
        while (true) {
            cout << "> ";
            string s = lireLigne();
            bool valide = !s.empty() && s.size() < 4;
            for (char c : s)
                if (c < '0' || c > '9') valide = false;
            if (valide) {
                int n = stoi(s);
                if (n >= min && n <= max) return n;
            }
            cout << "Choix invalide. Entrez un nombre entre " << min << " et " << max << ".\n";
        }
    }

    void couleur(Couleur c) {
#ifdef _WIN32
        int codes[] = { 7, 12, 10, 14, 11, 13, 9, 8, 15, 6, 2 };
        cout << flush;
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), codes[c]);
#else
        int codes[] = { 0, 91, 92, 93, 96, 95, 94, 90, 97, 33, 32 };
        cout << "\033[" << codes[c] << "m";
#endif
    }

    Couleur couleurPersonnage(const string& nom) {
        if (nom == "Nora") return CYAN;
        if (nom == "Adam") return BLEU;
        if (nom == "Maya") return MAGENTA;
        if (nom == "Elias") return JAUNE;
        if (nom == "Sam") return VERT;
        return NORMAL;
    }

    void son(bool grave) {
#ifdef _WIN32
        if (grave) Beep(196, 600);
        else Beep(880, 150);
#else
        (void)grave;
        cout << '\a' << flush;
#endif
    }

    void banniere() {
        couleur(ROUGE);
        cout << R"(
     _    _       _                                        _    _
    / \  / \     / \/\/\/\_______________________________/ \  / \
 __/   \/   \___/                                          \/   \__
)";
        couleur(NORMAL);
        cout << "\n          T H E   S I L E N T   F R E Q U E N C Y\n";
        couleur(GRIS);
        cout << "        Certains souvenirs ne devraient jamais être réécoutés.\n\n";
        couleur(NORMAL);
    }

    void question(const string& texte, bool decisif) {
        if (decisif) {
            couleur(ROUGE);
            cout << "♦ " << texte << "\n";
        } else {
            couleur(GRIS);
            cout << "♦ ";
            couleur(NORMAL);
            cout << texte << "\n";
        }
        couleur(NORMAL);
    }

    void choixEnregistre(bool decisif) {
        if (!decisif) {
            couleur(GRIS);
            cout << "   ♦ Choix enregistré.\n\n";
            couleur(NORMAL);
            return;
        }
        string phrases[] = {
            "CE CHOIX AURA DES CONSÉQUENCES.",
            "LA BANDE A TOUT ENREGISTRÉ. RIEN NE S'EFFACE.",
            "LA STATION S'EN SOUVIENDRA.",
            "CE CHOIX A ÉTÉ ENREGISTRÉ. IL REVIENDRA.",
            "QUELQUE PART, UNE BANDE TOURNE. ELLE A TOUT ENTENDU."
        };
        string phrase = phrases[rand() % 5];
        couleur(ROUGE);
        son(false);
        cout << "\n   ♦ ♦ ♦   " << phrase << "   ♦ ♦ ♦\n\n";
        couleur(NORMAL);
        this_thread::sleep_for(chrono::milliseconds(vitesse > 0 ? 900 : 0));
    }
}
