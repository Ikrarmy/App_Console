#include <iostream>
#include <string>
#include "GestionnaireHistoire.h"
#include "ConsequenceRelation.h"
#include "ConsequenceIndice.h"
#include "ConsequenceDrapeau.h"
#include "ConsequenceSecret.h"
#include "ConsequenceSurvie.h"
#include "SceneFrequence.h"
using namespace std;

Chapitre* GestionnaireHistoire::creerChapitre3() {
    Chapitre* ch = new Chapitre(3, "L'INTERVALLE MANQUANT",
        "22h50. Il y a trois ans, à cette heure-ci, Iris était encore avec eux.\n\n"
        "Le groupe se rassemble dans la salle de contrôle. Chacun a entendu sa bande ; "
        "chacun sait maintenant que sa mémoire lui a menti. Mais ensemble, leurs morceaux "
        "de vérité pourraient reconstituer la nuit entière.\n\n"
        "Tout se joue en 47 secondes. Entre 23h46 et 23h47, il y a trois ans, une "
        "surcharge a frappé la station, l'aile B s'est refermée, et Iris a disparu. "
        "Chacun d'eux a effacé une partie de ces 47 secondes : un rapport réécrit, une "
        "bande coupée, un levier, un avertissement ignoré, des coups qu'on a fait "
        "semblant de ne pas entendre.\n\n"
        "Dans moins d'une heure, l'horloge de la station marquera de nouveau 23h47.");
    ch->horaire = "Samedi, de 22h50 à 23h55";

    Scene* s1 = new Scene("Scène 1 — Les 47 secondes", "Nora",
        "Sur le tableau blanc de la salle de contrôle, Nora trace une ligne du temps. Chacun "
        "donne sa version. Rien ne concorde.\n\n"
        "Et au milieu de tout ça, la chronologie officielle : « Départ de tous à 23h30. » "
        "C'est elle qui l'a écrite. Elle le sait. Elle est la seule à le savoir.");
    s1->ajouterVariante("nora_cache_cassette",
        "Maya cherche un stylo dans le sac de Nora. Elle en sort la cassette de l'accueil, "
        "celle dont Nora disait qu'elle n'existait pas. Elle la pose sur la table, sans un mot.");
    s1->ajouterVariante("passage_restaure",
        "Maya fait écouter les 47 secondes restaurées. La voix d'Iris remplit la pièce.");
    s1->ajouterVariante("maya_avoue",
        "Maya a déjà avoué son montage. Les regards se tournent vers les autres.");
    s1->ajouterVariante("maya_efface",
        "La console a été formatée tout à l'heure. Maya jure qu'elle ne sait pas comment.");
    Choix* c = new Choix("Avouer qu'elle a réécrit la chronologie.",
        "« 23h30, c'est moi. J'ai réécrit le rapport pour qu'on ne soit pas accusés. » "
        "Le silence dure longtemps. Puis Sam murmure : « Merci de l'avoir dit. »");
    c->ajouterConsequence(new ConsequenceSecret("Nora"));
    c->ajouterConsequence(new ConsequenceRelation("Nora", "Maya", 1));
    c->ajouterConsequence(new ConsequenceRelation("Nora", "Sam", 1));
    c->ajouterConsequence(new ConsequenceRelation("Nora", "Elias", 1));
    c->ajouterConsequence(new ConsequenceDrapeau("nora_avoue"));
    c->groupe = "attitude";
    s1->ajouterChoix(c);
    c = new Choix("Accuser Maya d'avoir saboté les preuves.",
        "« C'est toi qui coupes, qui effaces, qui modifies. Comment te croire ? » "
        "Maya quitte la pièce en claquant la porte.");
    c->ajouterConsequence(new ConsequenceRelation("Nora", "Maya", -2));
    c->ajouterConsequence(new ConsequenceDrapeau("nora_accuse_maya"));
    c->groupe = "attitude";
    s1->ajouterChoix(c);
    c = new Choix("Reconstituer la nuit, minute par minute.",
        "Avec les preuves trouvées, la ligne se remplit : 23h46, surcharge. 23h46 et 30 "
        "secondes, quelqu'un baisse le levier. 23h47, l'aile B est scellée. Avec Iris dedans.",
        "preuve_technique");
    c->ajouterConsequence(new ConsequenceIndice(Indice("reconstitution", "La reconstitution",
        "23h46 surcharge ; 23h46m30 levier baissé ; 23h47 aile B scellée avec Iris à l'intérieur.",
        "La dernière nuit, reconstruite minute par minute à partir des preuves. 23h46 : surcharge. 23h46 et 30 secondes : quelqu'un baisse le levier d'isolement. 23h47 : l'aile B est scellée, avec Iris à l'intérieur. Cette heure, 23h47, revient sans cesse.")));
    c->ajouterConsequence(new ConsequenceDrapeau("reconstitution"));
    s1->ajouterChoix(c);
    s1->heure = "23h00";
    s1->lieu = this->trouverLieu("controle");
    s1->exploration = true;
    s1->decisif = true;
    ch->ajouterScene(s1);

    Scene* s2 = new Scene("Scène 2 — La Porte de l'aile B", "Adam",
        "La porte d'acier de l'aile B. Le levier d'isolement, à hauteur d'épaule. Le même "
        "qu'il y a trois ans. Sa main se souvient du geste avant lui.");
    s2->ajouterVariante("adam_avoue",
        "Les autres savent ce qu'il a fait. Ça ne rend pas le levier moins lourd.");
    s2->ajouterVariante("adam_cache",
        "La photo est toujours dans sa veste. « Tu aurais dû ouvrir la porte. »");
    s2->ajouterVariante("sam_avoue",
        "Sam lui a dit. Il y avait quelqu'un derrière cette porte, quand il l'a fermée.");
    c = new Choix("Attendre que Maya examine le mécanisme.",
        "Maya démonte le boîtier. « Le ressort est fatigué. Il faudra caler la porte quand "
        "on l'ouvrira. » Elle le regarde. « Merci d'avoir attendu. »");
    c->ajouterConsequence(new ConsequenceRelation("Adam", "Maya", 1));
    c->ajouterConsequence(new ConsequenceDrapeau("adam_attend"));
    s2->ajouterChoix(c);
    c = new Choix("Forcer le levier, maintenant.",
        "Le levier cède dans un craquement. La porte se soulève de vingt centimètres, puis "
        "se bloque. Quelque chose s'est cassé à l'intérieur du mécanisme.");
    c->ajouterConsequence(new ConsequenceDrapeau("adam_force"));
    s2->ajouterChoix(c);
    c = new Choix("Montrer la photo aux autres.",
        "Adam pose la photo sur la table. « Je l'ai trouvée en arrivant. Et c'est moi qui ai fermé "
        "cette porte, il y a trois ans. » Pour la première fois, il ne se justifie pas.",
        "adam_cache");
    c->ajouterConsequence(new ConsequenceIndice(Indice("photo", "La photo des six amis",
        "Au dos : « Tu aurais dû ouvrir la porte. »",
        "Une photo des six amis, souriants, Iris au milieu. Elle était scotchée sur le panneau électrique du local d'urgence. Au dos, une phrase écrite à la main : « Tu aurais dû ouvrir la porte. » Quelqu'un sait ce qu'Adam a fait cette nuit-là.")));
    c->ajouterConsequence(new ConsequenceSecret("Adam"));
    c->ajouterConsequence(new ConsequenceRelation("Adam", "Nora", 1));
    c->ajouterConsequence(new ConsequenceRelation("Adam", "Sam", 1));
    c->ajouterConsequence(new ConsequenceDrapeau("adam_photo"));
    s2->ajouterChoix(c);
    s2->heure = "23h30";
    s2->lieu = this->trouverLieu("couloirB");
    s2->decisif = true;
    ch->ajouterScene(s2);

    Scene* s3 = new SceneFrequence("Scène 3 — Le Signal", "Elias",
        "Au pupitre radio, Elias balaie les fréquences pour se calmer. Sur une fréquence "
        "qui devrait être vide, une porteuse. Faible, régulière.\n\n"
        "Quelqu'un émet. Pas depuis la station : depuis l'extérieur, à quelques kilomètres. "
        "En boucle, une voix synthétique répète : « Session 07. Session 07. »",
        7, "Elias tourne le bouton dans tous les sens. Plus rien. Quelqu'un, dehors, "
        "émettait peut-être pour eux. Ils ne le sauront pas.", "signal_perdu");
    s3->ajouterVariante("elias_avoue",
        "Depuis qu'il a parlé à Sam, il écoute autrement. Il ne cherche plus à avoir raison.");
    c = new Choix("Répondre sur la fréquence.",
        "« Ici Station 17. Qui est là ? » Silence. Puis, dans le haut-parleur, trois coups.");
    c->ajouterConsequence(new ConsequenceDrapeau("signal_repondu"));
    s3->ajouterChoix(c);
    c = new Choix("Couper l'émetteur.",
        "Elias arrache le câble d'antenne. Plus de signal. Plus de jeux. Il se sent mieux. "
        "Pour l'instant.");
    c->ajouterConsequence(new ConsequenceDrapeau("signal_coupe"));
    s3->ajouterChoix(c);
    c = new Choix("Enregistrer le signal pour l'analyser.",
        "Il lance un enregistrement. Sous la voix synthétique, très bas, une respiration.");
    c->ajouterConsequence(new ConsequenceIndice(Indice("signal", "Le signal extérieur",
        "Quelqu'un émet « Session 07 » depuis l'extérieur. On entend une respiration.",
        "Un enregistrement du signal capté au pupitre radio. Une voix synthétique répète « Session 07 » en boucle. Le signal vient de l'extérieur de la station, à quelques kilomètres. Sous la voix, très bas, on entend quelqu'un respirer.")));
    c->ajouterConsequence(new ConsequenceDrapeau("signal_enregistre"));
    s3->ajouterChoix(c);
    s3->heure = "23h47";
    s3->lieu = this->trouverLieu("radio");
    s3->decisif = true;
    ch->ajouterScene(s3);

    return ch;
}
