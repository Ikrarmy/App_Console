#include <iostream>
#include <string>
#include "Jeu.h"
#include "Console.h"
using namespace std;

void Jeu::lancer() {
    bool continuer = true;
    while (continuer) {
        this->afficherMenu();
        int choix = Console::lireEntier(1, 4);
        if (choix == 1) this->nouvellePartie();
        else if (choix == 2) this->afficherPersonnages();
        else if (choix == 3) this->afficherAPropos();
        else continuer = false;
    }
    Console::ecrire("\nCertains souvenirs ne devraient jamais être réécoutés. À bientôt.");
}

void Jeu::afficherMenu() const {
    Console::banniere();
    Console::ecrire("   1. Nouvelle partie");
    Console::ecrire("   2. Les personnages");
    Console::ecrire("   3. À propos");
    Console::ecrire("   4. Quitter\n");
}

void Jeu::nouvellePartie() {
    this->etat.reinitialiser();
    this->histoire.creerPersonnages(this->etat);

    Console::couleur(Console::GRIS);
    Console::ecrire("\n(Astuce : pendant qu'un texte s'écrit, appuyez sur ESPACE pour l'afficher d'un coup.)");
    Console::couleur(Console::NORMAL);
    this->histoire.raconterPrologue();

    Console::ecrire("Voulez-vous rencontrer les cinq personnages avant de commencer ?");
    Console::ecrire("  1. Oui (conseillé pour une première partie)");
    Console::ecrire("  2. Non, commencer directement");
    if (Console::lireEntier(1, 2) == 1) this->presenterPersonnages();
    this->afficherAide();

    for (Chapitre* ch : this->histoire.chapitres) {
        int debut = this->etat.compterDecisions();
        ch->jouer(this->etat);
        this->histoire.conclureChapitre(ch->numero, this->etat);
        Console::pause();
        if (ch->numero < 5) {
            this->histoire.resumerChapitre(ch->numero, this->etat, debut);
            Console::pause();
        }
    }

    this->histoire.raconterEpilogue(this->etat);
    Console::pause();
    this->afficherBilan();
}

void Jeu::presenterPersonnages() {
    for (PersonnageJouable* p : this->etat.listerJouables()) {
        Console::titre(p->nom + " — " + p->role);
        p->afficherProfil();
        Console::ecrire("\nCe que " + p->nom + " pense des autres :");
        this->etat.afficherRelationsDe(p->nom);
        Console::pause();
    }
}

void Jeu::afficherAide() const {
    Console::titre("AVANT DE COMMENCER");
    Console::ecrire("Pendant une scène, tapez le numéro d'un choix, ou :");
    Console::ecrire("  I = indices (fiche détaillée de chaque indice)");
    Console::ecrire("  R = relations du personnage que vous jouez (de -5 à +5)");
    Console::ecrire("  P = personnages");
    Console::ecrire("  L = plans des lieux découverts");
    Console::ecrire("  ESPACE (pendant qu'un texte s'écrit) = afficher tout le texte d'un coup\n");
    Console::question("Une question précédée d'un losange gris : une décision ordinaire.", false);
    Console::question("Une question précédée d'un losange rouge : une décision lourde de conséquences.", true);
    Console::ecrire("\nAttention : certains choix sont chronométrés.");
    Console::pause();
}

void Jeu::afficherBilan() {
    Console::titre("BILAN DE VOTRE PARTIE");
    this->etat.afficherBilanDecisions();
    this->etat.afficherResumeIndices();
    Console::ecrire("Indices trouvés : " + to_string(this->etat.compterIndices()) + " / "
                    + to_string(GestionnaireHistoire::NOMBRE_INDICES));
    this->etat.afficherRelations();
    Console::ecrire("Rejouez pour découvrir ce que les autres personnages savaient,");
    Console::ecrire("et pour trouver la fin cachée.");
    Console::pause();
}

void Jeu::afficherPersonnages() {
    this->etat.reinitialiser();
    this->histoire.creerPersonnages(this->etat);
    Console::titre("LES PERSONNAGES");
    this->etat.afficherPersonnages();
    Console::pause();
}

void Jeu::afficherAPropos() const {
    Console::titre("À PROPOS");
    Console::ecrire(
        "The Silent Frequency est une histoire d'horreur psychologique dont vous décidez la "
        "suite. Cinq amis reviennent, une nuit, dans la station de radio où leur amie Iris a "
        "disparu il y a trois ans. Chacun se souvient de cette nuit autrement.\n\n"
        "Vous les incarnez tour à tour, scène après scène. Parfois, c'est vous qui choisissez "
        "qui suivre. Chacun a un secret, une faiblesse et un avis sur chacun des autres : la "
        "confiance va de -5 (hostile) à +5 (confiance totale), et elle change avec vos choix.\n\n"
        "En explorant, vous trouvez des indices et découvrez de nouveaux lieux. Certaines "
        "décisions sont chronométrées, deux énigmes vous attendent, et dans certaines scènes "
        "vous pouvez faire plusieurs choses avant de continuer, mais pas tout.\n\n"
        "Vos choix décident de qui survit et de la fin : il en existe quatre, dont une "
        "cachée. Après la fin, un dernier chapitre vous montre ce que chaque choix a causé.\n\n"
        "Pendant une scène, tapez le numéro d'un choix, ou :\n"
        "  I pour voir les indices, R pour les relations, P pour les personnages,\n"
        "  L pour les plans des lieux. ESPACE affiche tout un texte d'un coup.\n\n"
        "Un losange rouge devant une question annonce une décision lourde de conséquences. "
        "Un losange gris, une décision ordinaire.\n\n"
        "Certaines conséquences sont immédiates. D'autres ne se révèlent que bien plus tard.");
    Console::pause();
}
