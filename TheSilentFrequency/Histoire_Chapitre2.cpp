#include <iostream>
#include <string>
#include "GestionnaireHistoire.h"
#include "ConsequenceRelation.h"
#include "ConsequenceIndice.h"
#include "ConsequenceDrapeau.h"
#include "ConsequenceSecret.h"
#include "ConsequenceSurvie.h"
using namespace std;

Chapitre* GestionnaireHistoire::creerChapitre2() {
    Chapitre* ch = new Chapitre(2, "LA LECTURE",
        "21h45. Après la transmission de la salle de contrôle, plus personne ne parle de "
        "partir.\n\n"
        "À côté de la salle de contrôle se trouvent les cabines d'écoute : cinq petites "
        "pièces insonorisées où, il y a trois ans, chacun enregistrait sa partie du "
        "projet. Ce soir, sur chaque magnétophone, une bande attend. Sur chaque bande, un "
        "nom écrit à la main. Quelqu'un a tout préparé, comme s'il connaissait leurs "
        "places par cœur.\n\n"
        "Ces bandes sont les vrais enregistrements de la séance 06. Pas des souvenirs : "
        "des preuves. Et chacune contredit l'histoire que son propriétaire se raconte "
        "depuis trois ans.\n\n"
        "Dans ce chapitre, chacun va écouter la sienne. Seul. Ce qu'ils décideront d'en "
        "faire, avouer, cacher ou effacer, ne sera pas oublié.");
    ch->horaire = "Samedi, de 21h45 à 22h45";

    Scene* s1 = new Scene("Scène 1 — La Bande coupée", "Maya",
        "Sa bande l'a renvoyée vers la salle de contrôle. Maya compare les bandes d'archive avec l'horloge de la console. À 23h46, il y a "
        "trois ans, il manque 47 secondes. Une coupe nette, propre, professionnelle.\n\n"
        "Elle reconnaît sa propre façon de travailler. C'est elle qui a fait cette coupe. "
        "Elle croyait supprimer un parasite. Ce n'était pas un parasite.");
    s1->ajouterVariante("ch1_issue_accusation",
        "Depuis l'accusation de tout à l'heure, Adam reste seul près de la porte. Personne ne lui parle.");
    s1->ajouterVariante("maya_supprime",
        "Le fichier qu'elle a supprimé tout à l'heure contenait la version complète. Il ne reste que la bande coupée.");
    s1->ajouterVariante("maya_copie",
        "Sur sa clé USB, la copie de SESSION_06_FINAL. Les 47 secondes y sont peut-être encore.");
    Choix* c = new Choix("Avouer au groupe qu'elle a coupé la bande.",
        "« C'est moi. Il y a trois ans, j'ai coupé ce passage. » Adam la fixe longtemps. "
        "Il l'accuse de ça depuis trois ans. Elle vient de lui donner raison, et il ne dit rien.");
    c->ajouterConsequence(new ConsequenceSecret("Maya"));
    c->ajouterConsequence(new ConsequenceRelation("Maya", "Adam", 2));
    c->ajouterConsequence(new ConsequenceRelation("Maya", "Nora", 1));
    c->ajouterConsequence(new ConsequenceDrapeau("maya_avoue"));
    s1->ajouterChoix(c);
    c = new Choix("Restaurer les 47 secondes à partir de sa copie.",
        "La voix d'Iris sort des haut-parleurs, claire : « Après une surcharge, la porte de "
        "l'aile B retombe toute seule. Et ne coupez jamais le disjoncteur général, il est "
        "relié aux batteries. » Maya enregistre chaque mot.",
        "maya_copie");
    c->ajouterConsequence(new ConsequenceIndice(Indice("avertissement_iris", "Les 47 secondes restaurées",
        "Iris : la porte de l'aile B retombe après une surcharge ; ne jamais couper le disjoncteur général.",
        "Les 47 secondes que Maya avait coupées il y a trois ans, enfin restaurées. Iris y donne deux avertissements : après une surcharge, la porte de l'aile B retombe toute seule ; et il ne faut jamais couper le disjoncteur général, car il est relié aux batteries de secours.")));
    c->ajouterConsequence(new ConsequenceDrapeau("passage_restaure"));
    s1->ajouterChoix(c);
    c = new Choix("Effacer toutes les traces de son montage.",
        "Maya formate la console. Plus de coupe, plus de preuve, plus de questions. "
        "Elle se sent soulagée. Elle ne sait pas encore ce qu'elle vient de perdre.");
    c->ajouterConsequence(new ConsequenceDrapeau("maya_efface"));
    s1->ajouterChoix(c);
    s1->heure = "21h50";
    s1->lieu = this->trouverLieu("controle");
    s1->decisif = true;
    ch->ajouterScene(s1);

    Scene* s2 = new Scene("Scène 2 — Sa propre voix", "Elias",
        "Cabine 3. La bande porte son nom. Il appuie sur lecture.\n\n"
        "Sa voix, il y a trois ans : « Iris exagère, comme d'habitude. Laisse tomber. »\n"
        "Puis celle d'Iris, tout près du micro : « Elias, je te le dis à toi parce que tu "
        "es le seul qui réfléchit. Le tableau principal chauffe. Il ne faut pas y toucher. »\n\n"
        "Derrière lui, la porte grince. Sam est là. Elle a tout entendu.");
    s2->ajouterVariante("elias_avertissement",
        "Il le savait déjà. La ligne raturée, dans les archives. Cette fois, il ne peut plus faire semblant.");
    c = new Choix("Admettre devant Sam qu'Iris l'avait prévenu.",
        "« Elle m'avait prévenu. Le tableau, la surchauffe. Je ne l'ai pas crue. » "
        "Sam ne dit rien. Elle pose simplement la main sur son épaule.");
    c->ajouterConsequence(new ConsequenceSecret("Elias"));
    c->ajouterConsequence(new ConsequenceRelation("Elias", "Sam", 2));
    c->ajouterConsequence(new ConsequenceDrapeau("elias_avoue"));
    c->groupe = "reaction";
    s2->ajouterChoix(c);
    c = new Choix("Affirmer que la bande est truquée.",
        "« C'est un montage. Maya sait faire ça, non ? » Sam recule. Elle ne le croit pas.");
    c->ajouterConsequence(new ConsequenceRelation("Elias", "Sam", -1));
    c->ajouterConsequence(new ConsequenceRelation("Elias", "Maya", -1));
    c->ajouterConsequence(new ConsequenceDrapeau("elias_nie"));
    c->groupe = "reaction";
    s2->ajouterChoix(c);
    c = new Choix("Glisser la bande dans sa poche.",
        "Il éjecte la cassette et la range sans un mot. Sam le regarde faire.");
    c->ajouterConsequence(new ConsequenceIndice(Indice("bande_elias", "La bande d'Elias",
        "Iris avait prévenu Elias : le tableau principal chauffait.",
        "Une cassette au nom d'Elias, trouvée dans la cabine d'écoute n°3. Iris lui confie que le tableau électrique principal chauffe et qu'il ne faut pas y toucher. Sur la bande, Elias répond qu'elle exagère.")));
    c->ajouterConsequence(new ConsequenceDrapeau("elias_garde"));
    s2->ajouterChoix(c);
    s2->heure = "22h05";
    s2->lieu = this->trouverLieu("cabines");
    s2->exploration = true;
    s2->decisif = true;
    ch->ajouterScene(s2);

    Scene* s3 = new Scene("Scène 3 — La Chambre d'écho", "Sam",
        "La chambre d'écho absorbe tous les sons. Sam entend son propre cœur. Adam l'a "
        "accompagnée ; il refuse de la laisser seule.\n\n"
        "Et soudain, le souvenir revient en entier. Trois coups. Silence. Trois coups. "
        "Cette nuit-là, après que tout le monde était sorti.\n\n"
        "Adam la regarde : « Sam... tu as entendu quelque chose, cette nuit-là ? »");
    s3->ajouterVariante("sam_objet",
        "Elle fait tourner le bracelet d'Iris. À l'intérieur, une inscription gravée : B-7.");
    s3->ajouterVariante("sam_ignore",
        "Tout à l'heure, elle s'est éloignée de la porte. Comme il y a trois ans. Elle s'en veut.");
    c = new Choix("Tout dire à Adam : elle avait entendu Iris frapper.",
        "Adam devient très pâle. « Alors il y avait quelqu'un. Quand j'ai baissé le levier, "
        "il y avait quelqu'un. » Il s'assoit par terre. Sam s'assoit à côté de lui.");
    c->ajouterConsequence(new ConsequenceSecret("Sam"));
    c->ajouterConsequence(new ConsequenceRelation("Sam", "Adam", 1));
    c->ajouterConsequence(new ConsequenceDrapeau("sam_avoue"));
    s3->ajouterChoix(c);
    c = new Choix("Se taire, encore une fois.",
        "« Non. Rien. » Adam sait qu'elle ment. Il ne la croit plus tout à fait.");
    c->ajouterConsequence(new ConsequenceRelation("Sam", "Adam", -1));
    c->ajouterConsequence(new ConsequenceDrapeau("sam_tait"));
    s3->ajouterChoix(c);
    c = new Choix("Suivre les coups.",
        "Sam fait signe à Adam de rester près de la porte et soulève un panneau du sol. Dessous, une trappe marquée B-7. Le verrou a été "
        "ouvert... de l'intérieur.");
    c->ajouterConsequence(new ConsequenceIndice(Indice("trappe_b7", "La trappe B-7",
        "Une trappe de maintenance relie la chambre d'écho à l'aile B. Ouverte de l'intérieur.",
        "Sous un panneau du sol de la chambre d'écho, une trappe de maintenance marquée B-7. Elle mène vers l'aile B. Son verrou a été ouvert de l'intérieur : quelqu'un est sorti par là.")));
    c->ajouterConsequence(new ConsequenceDrapeau("trappe_trouvee"));
    s3->ajouterChoix(c);
    s3->heure = "22h25";
    s3->lieu = this->trouverLieu("echo");
    ch->ajouterScene(s3);

    return ch;
}
