#include <iostream>
#include <string>
#include "GestionnaireHistoire.h"
using namespace std;

void GestionnaireHistoire::creerLieux() {
    this->lieux.push_back(new Lieu("hall", "Le hall d'accueil",
        "                    +--------------[ SALLE DE CONTRÔLE ]---------------+\n"
        "                    |                                                  |\n"
        "                    |  [Fenêtre]                         [Fenêtre]     |\n"
        "        Archives <-                                                    |\n"
        "                                                                       |\n"
        "                    |     +--------------------------+                   -> Couloir B\n"
        "                    |     |  COMPTOIR DE L'ACCUEIL   |     [Banc]\n"
        "                    |     |  (lecteur de cassettes)  |                 |\n"
        " Local d'urgence <-       +--------------------------+                 |\n"
        "                                                                       |\n"
        "                    |  [Tableau d'affichage]       [Plante morte]      |\n"
        "                    |                                                  |\n"
        "                    +-----------[ PORTE D'ENTRÉE (sortie) ]------------+\n"));

    this->lieux.push_back(new Lieu("controle", "La salle de contrôle",
        "                    +-------------------[ FENÊTRES ]-------------------+\n"
        "                    |                                                  |\n"
        "                    |  +--------------------------------------------+  |\n"
        "                    |  |   CONSOLE PRINCIPALE  (table de mixage)    |  |\n"
        "                    |  +--------------------------------------------+  |\n"
        "     Salle radio <-       [Haut-parleurs]              [Grand écran]     -> Cabines d'écoute\n"
        "\n"
        "                    |  [Vieil ordinateur]    [Système de diffusion]    |\n"
        "                    |                                                  |\n"
        "                    |  [Tableau blanc]           [Étagère à bandes]    |\n"
        "                    |                                                  |\n"
        "                    +----------------[ HALL D'ACCUEIL ]----------------+\n"));

    this->lieux.push_back(new Lieu("urgence", "Le local d'urgence",
        "                    +--------------------------------------------------+\n"
        "                    |                                                  |\n"
        "                    |  [Panneau électrique éventré]                    |\n"
        "                    |    (une photo est scotchée dessus)               |\n"
        "                    |                                                  |\n"
        "                    |                          [Téléphone mural]         -> Hall d'accueil\n"
        "                    |\n"
        "                    |  [Armoire à fusibles]        [Extincteur]        |\n"
        "                    |                                                  |\n"
        "                    |  (aucune fenêtre)                                |\n"
        "                    |                                                  |\n"
        "                    +--------------------------------------------------+\n"));

    this->lieux.push_back(new Lieu("archives", "La salle des archives",
        "                    +--------------------------------------------------+\n"
        "                    |                                                  |\n"
        "                    |  [Armoire]  [Armoire]  [Armoire]  [Armoire]      |\n"
        "                    |   ECHO-1     ECHO-2     ECHO-3    ECHO-4         |\n"
        "                    |                                                  |\n"
        "                    |        +------------------------+                  -> Hall d'accueil\n"
        "                    |        |    TABLE DE LECTURE    |\n"
        "                    |        +------------------------+                |\n"
        "                    |                                                  |\n"
        "                    |  [Cartons de dossiers]       [Petite fenêtre]    |\n"
        "                    |                                                  |\n"
        "                    +--------------------------------------------------+\n"));

    this->lieux.push_back(new Lieu("couloirB", "Le couloir B",
        "                    +------[ PORTE D'ACIER -> AILE B (scellée) ]-------+\n"
        "                    |                                                  |\n"
        "                    |            [Levier d'isolement]                  |\n"
        "                    |                                                  |\n"
        "                    |  [Porte scellée B-1]     [Porte scellée B-2]       -> Chambre d'écho\n"
        "                    |\n"
        "                    |  [Placard technique]     [Porte scellée B-3]     |\n"
        "  Hall d'accueil <-     (haut-parleur au plafond)                      |\n"
        "                                                                       |\n"
        "                    |  [Néons qui clignotent]                          |\n"
        "                    |                                                  |\n"
        "                    +--------------------------------------------------+\n"));

    this->lieux.push_back(new Lieu("cabines", "Les cabines d'écoute",
        "                    +--------------------------------------------------+\n"
        "                    |                                                  |\n"
        "                    | +--------+ +--------+ +--------+ +--------+      |\n"
        "                    | |CABINE 1| |CABINE 2| |CABINE 3| |CABINE 4|      |\n"
        "                    | |  Maya  | |  Nora  | | Elias  | |  Sam   |      |\n"
        "                    | +--  ----+ +--  ----+ +--  ----+ +--  ----+      |\n"
        "        Contrôle <-                                                    |\n"
        "                       [Bandes étiquetées à leurs noms]                |\n"
        "                    |  [Magnétophones]         [Vitre insonorisée]     |\n"
        "                    |                                                  |\n"
        "                    |  [Cabine 5 : Adam]                               |\n"
        "                    +--------------------------------------------------+\n"));

    this->lieux.push_back(new Lieu("echo", "La chambre d'écho",
        "                    +------[ MOUSSE ANTI-ÉCHO SUR TOUS LES MURS ]------+\n"
        "                    |                                                  |\n"
        "                    |  ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^  |\n"
        "                    |                                                  |\n"
        "                    |               [Micro sur pied]                   |\n"
        "       Couloir B <-                                                    |\n"
        "                           [Panneau du sol]   (il sonne creux)         |\n"
        "                    |                                                  |\n"
        "                    |  [Chaise]                   [Câbles enroulés]    |\n"
        "                    |  ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^  |\n"
        "                    |  (aucune fenêtre, aucun bruit)                   |\n"
        "                    +--------------------------------------------------+\n"));

    this->lieux.push_back(new Lieu("radio", "La salle radio",
        "                    +--[ Fenêtre ]-------[ Échelle -> toit ]-----------+\n"
        "                    |                                                  |\n"
        "                    |  +-------------------------------+               |\n"
        "                    |  |  PUPITRE RADIO  (récepteur)   |    [Casque]   |\n"
        "                    |  +-------------------------------+               |\n"
        "                    |                                                    -> Salle de contrôle\n"
        "                    |  [Carte des fréquences au mur]\n"
        "                    |                                                  |\n"
        "                    |  [Câble d'antenne : il monte vers le toit]       |\n"
        "                    |                                                  |\n"
        "                    |  [Chaise renversée]                              |\n"
        "                    +--------------------------------------------------+\n"));

    this->lieux.push_back(new Lieu("aileB", "L'aile B",
        "                    +--------------------------------------------------+\n"
        "                    |                                                  |\n"
        "                    |  +------------------------------+                |\n"
        "                    |  |  LOCAL TECHNIQUE             |                |\n"
        "                    |  |  [Tableau électrique         |                |\n"
        "                    |  |   principal]                 |                |\n"
        "                    |  |  [Disjoncteur général :      |                  -> Cabine d'Iris\n"
        "                    |  |   grande poignée rouge]      |\n"
        "                    |  |  [Batteries de secours]      |                |\n"
        "                    |  +-----------    ---------------+                |\n"
        "                    |                                                  |\n"
        "                    |  [Néons qui grésillent]     (odeur d'ozone)      |\n"
        "                    |  [Barres de fer au sol]   [Traces de brûlé]      |\n"
        "                    |                                                  |\n"
        "                    +----------[ PORTE D'ACIER -> COULOIR B ]----------+\n"));

    this->lieux.push_back(new Lieu("cabineIris", "La cabine d'Iris",
        "                    +-----------------[ VITRE BRISÉE ]-----------------+\n"
        "                    |                                                  |\n"
        "                    |  [Micro]                 [Bureau d'Iris]         |\n"
        "                    |                           (coffret métallique)   |\n"
        "          Aile B <-                                                    |\n"
        "                       [Casque abandonné]                              |\n"
        "                    |                                                  |\n"
        "                    |        +-------------------+                     |\n"
        "                    |        |  TRAPPE DANS LE   |  ==> passage B-7    |\n"
        "                    |        |       SOL         |   (vers la chambre  |\n"
        "                    |        +-------------------+    d'écho)          |\n"
        "                    +--------------------------------------------------+\n"));

    this->lieux.push_back(new Lieu("toit", "Le toit et le mât d'antenne",
        "                                 /\\\n"
        "                                /  \\     MÂT D'ANTENNE\n"
        "                                 ||\n"
        "                                 ||     <- échelle couverte de givre\n"
        "         ~ ~ vent ~ ~            ||               ~ ~ tempête ~ ~\n"
        "                                 ||\n"
        "               ==================||==================\n"
        "                         [ base du mât ]\n"
        "\n"
        "               [Corde de sécurité]       [Antenne relais]\n"
        "               [Garde-corps]             [Trappe d'accès au toit]\n"
        "                                          (échelle -> salle radio)\n"));
}

Lieu* GestionnaireHistoire::trouverLieu(const string& id) const {
    for (Lieu* l : this->lieux)
        if (l->id == id) return l;
    return nullptr;
}
