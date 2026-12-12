#include <iostream>
#include <string>
#include "GestionnaireHistoire.h"
#include "ConsequenceRelation.h"
#include "ConsequenceIndice.h"
#include "ConsequenceDrapeau.h"
#include "ConsequenceSecret.h"
#include "ConsequenceSurvie.h"
using namespace std;

Chapitre* GestionnaireHistoire::creerChapitre5() {
    Chapitre* ch = new Chapitre(5, "LA DERNIÈRE TRANSMISSION",
        "Trois heures du matin. Depuis près de deux heures, les survivants sont restés "
        "dans la cabine d'Iris, à relire ce qu'ils avaient trouvé, sans parler. Dehors, "
        "la tempête s'est levée. Le vent fait gémir l'antenne sur le toit.\n\n"
        "Puis les haut-parleurs de toute la station s'allument en même temps. Une voix "
        "synthétique annonce :\n\n"
        "SESSION 07 — ENREGISTREMENT COMPLET\n\n"
        "Le fichier contient tout : leurs voix d'il y a trois ans, et celles de cette "
        "nuit. Leurs aveux, leurs mensonges, leurs décisions. Quelqu'un a enregistré "
        "chaque mot depuis leur arrivée.\n\n"
        "C'est le dernier chapitre. Tout ce que vous avez fait depuis le début va décider "
        "de la fin.");
    ch->horaire = "Dimanche, de 3h00 à l'aube (6h30)";

    Scene* s1 = new Scene("Scène 1 — Les Coups", "Sam",
        "Trois coups. Silence. Trois coups. Ils viennent de la trappe, sous leurs pieds.\n\n"
        "Cette fois, Sam ne se raconte pas d'histoire. Elle sait ce qu'elle entend.");
    s1->ajouterVariante("mort_Adam", "Adam lui avait promis de ne plus la laisser seule.");
    Choix* c = new Choix("Raconter enfin ce qu'elle a entendu il y a trois ans.",
        "« J'ai entendu Iris frapper. Après, quand on pensait que tout le monde était sorti. "
        "Je me suis dit que c'était la bande. » Les mots sortent enfin.",
        "sam_tait");
    c->ajouterConsequence(new ConsequenceSecret("Sam"));
    c->ajouterConsequence(new ConsequenceDrapeau("sam_avoue"));
    s1->ajouterChoix(c);
    c = new Choix("Descendre dans la trappe.",
        "Au fond du passage, un petit émetteur à piles diffuse trois coups en boucle. "
        "Quelqu'un l'a posé là récemment. Pas un fantôme. Quelqu'un.");
    c->ajouterConsequence(new ConsequenceIndice(Indice("emetteur", "L'émetteur à piles",
        "Les coups venaient d'un émetteur posé récemment dans le passage B-7.",
        "Un petit émetteur à piles, posé au fond du passage B-7. C'est lui qui diffuse les trois coups en boucle. Les piles sont neuves : quelqu'un l'a installé il y a peu de temps. Pas un fantôme. Quelqu'un de bien vivant.")));
    c->ajouterConsequence(new ConsequenceDrapeau("emetteur_trouve"));
    c->groupe = "bouger";
    s1->ajouterChoix(c);
    c = new Choix("Rester avec le groupe.",
        "Sam prend la main de Nora. Les coups s'arrêtent d'eux-mêmes.");
    c->ajouterConsequence(new ConsequenceRelation("Sam", "Nora", 1));
    c->groupe = "bouger";
    s1->ajouterChoix(c);
    s1->heure = "3h05";
    s1->lieu = this->trouverLieu("cabineIris");
    s1->exploration = true;
    ch->ajouterScene(s1);

    Scene* s2 = new Scene("Scène 2 — L'Antenne", "Elias",
        "Elias remonte jusqu'à la salle radio, puis grimpe par l'échelle jusqu'au toit. La Session 07 est diffusée vers l'extérieur, sur toutes les fréquences. Leurs "
        "secrets partent dans la nuit.\n\n"
        "Le seul moyen de couper la diffusion : monter sur le mât d'antenne, sur le toit, "
        "en pleine tempête. Il faudra que quelqu'un tienne la corde de sécurité.");
    s2->delai = 10;
    s2->choixParDefaut = 2;
    s2->ajouterVariante("signal_coupe",
        "Il a arraché un câble il y a quelques heures. Ça n'a rien arrêté. Celui qui émet a prévu un relais.");
    s2->ajouterVariante("mort_Maya", "Maya aurait su comment faire depuis le pupitre. Maya n'est plus là.");
    c = new Choix("Monter sur le mât pour couper la diffusion.",
        "Elias attache la corde à sa ceinture et commence à grimper. L'échelle est couverte de givre.");
    ConsequenceSurvie* mortElias = new ConsequenceSurvie("Elias",
        "À mi-hauteur, une rafale l'arrache de l'échelle. La corde se tend... puis glisse. "
        "En bas, personne ne la tenait vraiment : depuis les accusations, chacun reste dans "
        "son coin, et chacun pensait qu'un autre s'en chargeait. Elias tombe. La chute dure "
        "deux secondes.",
        "À mi-hauteur, une rafale l'arrache de l'échelle. La corde se tend d'un coup : en "
        "bas, le groupe la tient, tous ensemble. Depuis que les secrets sont sortis, ils ne "
        "se lâchent plus. Elias coupe la diffusion et redescend, livide mais vivant.",
        "Le groupe s'est brisé bien avant la tempête. Une accusation lancée devant tout le "
        "monde a suffi pour que chacun se replie dans son coin, et aucun aveu n'est venu "
        "recoller les morceaux. Alors, quand Elias est monté sur le mât, la corde de sécurité "
        "reposait sur des gens qui ne se faisaient plus confiance. Une seule chose pouvait le "
        "sauver : un aveu sincère, celui d'Adam ou celui de Nora, qui aurait ressoudé le groupe.",
        "Une corde ne tient que si quelqu'un la tient. La confiance, c'est pareil : on ne "
        "s'aperçoit qu'elle a lâché qu'au moment où l'on tombe. Sur qui comptez-vous, "
        "aujourd'hui, sans jamais le lui dire ? Et qui compte sur vous sans que vous le "
        "sachiez ?");
    mortElias->ajouterDanger("final_accusation");
    mortElias->ajouterDanger("nora_accuse_maya");
    mortElias->ajouterProtection("adam_avoue");
    mortElias->ajouterProtection("nora_avoue");
    c->ajouterConsequence(mortElias);
    c->ajouterConsequence(new ConsequenceDrapeau("diffusion_coupee"));
    s2->ajouterChoix(c);
    c = new Choix("Laisser la diffusion continuer.",
        "« Qu'ils entendent. Après trois ans, c'est peut-être juste. » Elias s'assoit et écoute.");
    c->ajouterConsequence(new ConsequenceDrapeau("diffusion_continue"));
    s2->ajouterChoix(c);
    c = new Choix("Copier la transmission sur une bande vierge.",
        "Il enregistre tout. Quoi qu'il arrive, il restera une preuve.");
    c->ajouterConsequence(new ConsequenceDrapeau("transmission_copiee"));
    s2->ajouterChoix(c);
    s2->heure = "3h40";
    s2->lieu = this->trouverLieu("toit");
    s2->decisif = true;
    ch->ajouterScene(s2);

    Scene* s3 = new Scene("Scène 3 — La Dernière Transmission", "Nora",
        "L'aube grise les fenêtres de la salle de contrôle. Les survivants se tiennent autour de la console. Les "
        "bandes d'origine sont là, empilées. Tout ce qui s'est passé il y a trois ans, et "
        "tout ce qui s'est passé cette nuit.\n\n"
        "C'est à Nora de décider ce qu'ils en feront.");
    s3->ajouterVariante("mort_Adam", "Adam ne verra pas le jour se lever.");
    s3->ajouterVariante("mort_Maya", "La place de Maya, devant la console, est vide.");
    s3->ajouterVariante("mort_Elias", "Dehors, au pied du mât, une forme sous une bâche.");
    s3->ajouterVariante("carnet_lu", "Le carnet d'Iris est posé sur les bandes, ouvert.");
    s3->ajouterVariante("carnet_brule", "Il ne reste du carnet d'Iris qu'une odeur de brûlé.");
    c = new Choix("Diffuser tous les enregistrements : la vérité entière.",
        "Nora pousse tous les curseurs. Leurs voix, leurs mensonges, leurs aveux partent sur les ondes.");
    c->ajouterConsequence(new ConsequenceDrapeau("final_diffuser"));
    s3->ajouterChoix(c);
    c = new Choix("Détruire les bandes et partir.",
        "Une à une, les bandes finissent dans le feu. Le passé brûle bien.");
    c->ajouterConsequence(new ConsequenceDrapeau("final_detruire"));
    s3->ajouterChoix(c);
    c = new Choix("Raconter la version officielle : un accident, rien de plus.",
        "« On dira que c'était un accident. Comme la dernière fois. » Personne ne proteste.");
    c->ajouterConsequence(new ConsequenceDrapeau("final_mentir"));
    s3->ajouterChoix(c);
    s3->heure = "6h20";
    s3->lieu = this->trouverLieu("controle");
    s3->decisif = true;
    ch->ajouterScene(s3);

    return ch;
}
