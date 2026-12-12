#include <iostream>
#include <string>
#include "GestionnaireHistoire.h"
#include "ConsequenceRelation.h"
#include "ConsequenceIndice.h"
#include "ConsequenceDrapeau.h"
#include "ConsequenceSecret.h"
#include "ConsequenceSurvie.h"
#include "SceneCode.h"
using namespace std;

Chapitre* GestionnaireHistoire::creerChapitre4() {
    Chapitre* ch = new Chapitre(4, "CE QUE NOUS AVONS ENTERRÉ",
        "Minuit dix. Le courant principal a sauté. Seules les batteries de secours "
        "bourdonnent encore.\n\n"
        "Derrière la porte d'acier du couloir B se trouve l'aile B : le local technique "
        "avec le tableau électrique principal, et tout au fond, la cabine "
        "d'enregistrement d'Iris. C'est là qu'elle travaillait la dernière nuit. C'est là "
        "que l'enquête n'est jamais entrée : la porte était scellée, et le propriétaire a "
        "refusé de la rouvrir.\n\n"
        "Plus personne ne propose de partir. Si une réponse existe, elle est derrière "
        "cette porte.\n\n"
        "Attention : l'aile B est dangereuse. Les décisions prises depuis le début de la "
        "soirée peuvent maintenant coûter une vie.");
    ch->horaire = "Nuit de samedi à dimanche, de 0h10 à 1h40";

    Scene* s1 = new Scene("Scène 1 — L'Aile B", "Adam",
        "Devant la porte d'acier, le couloir B sent l'ozone et la poussière brûlée qui s'échappent de l'aile. Les néons clignotent "
        "par à-coups : chaque surcharge fait trembler les murs.\n\n"
        "Il faut passer sous la porte. Et vite : la prochaine surcharge arrive.");
    s1->delai = 10;
    s1->choixParDefaut = 3;
    s1->ajouterVariante("adam_force",
        "Le levier qu'il a forcé pend, tordu. La porte n'est levée que de vingt centimètres, "
        "et elle tremble à chaque surcharge.");
    s1->ajouterVariante("adam_attend",
        "Maya a calé le mécanisme. La porte s'ouvre lentement, en grinçant, mais elle tient.");
    Choix* c = new Choix("Entrer en premier, seul.",
        "« Restez derrière moi. » Adam s'allonge et commence à se glisser sous la porte.");
    ConsequenceSurvie* mortAdam = new ConsequenceSurvie("Adam",
        "Il est à mi-chemin quand une surcharge traverse le couloir. Le mécanisme, cassé "
        "depuis qu'il a forcé le levier, lâche d'un coup. La porte retombe de tout son "
        "poids. Adam n'a pas le temps de crier. Il est mort sous la porte qu'il avait "
        "fermée sur Iris, trois ans plus tôt.",
        "Une surcharge traverse le couloir. Adam se souvient : « Après une surcharge, cette "
        "porte retombe toute seule. » Il se jette en avant. La porte s'écrase derrière ses "
        "talons, à quelques centimètres.",
        "Il y a trois ans, Adam a tiré un levier pour protéger les autres, et une porte "
        "d'acier s'est refermée sur Iris. Cette nuit, devant la même porte, il n'a pas voulu "
        "attendre : il a forcé le mécanisme, et l'a cassé sans le savoir. Quand il a fallu "
        "passer dessous, il est entré le premier, seul, pour que personne d'autre ne prenne "
        "le risque. Une seule chose pouvait le sauver : savoir que cette porte retombe après "
        "chaque surcharge. C'était écrit dans le rapport de maintenance, et dit dans les 47 "
        "secondes coupées de la bande.",
        "Vouloir protéger tout le monde, seul, c'est souvent décider à leur place. Et "
        "refuser d'attendre, c'est parfois refuser d'apprendre. Quand avez-vous, vous aussi, "
        "foncé parce que vous pensiez être le seul à pouvoir agir ?");
    mortAdam->ajouterDanger("adam_force");
    mortAdam->ajouterProtection("adam_rapport");
    mortAdam->ajouterProtection("passage_restaure");
    c->ajouterConsequence(mortAdam);
    c->ajouterConsequence(new ConsequenceDrapeau("adam_seul"));
    s1->ajouterChoix(c);
    c = new Choix("Caler la porte avec une barre de fer avant d'entrer.",
        "Adam coince une barre sous la porte. Une surcharge fait trembler le couloir ; la "
        "porte tente de retomber et s'arrête net sur la barre. Ils entrent tous.");
    c->ajouterConsequence(new ConsequenceDrapeau("porte_calee"));
    s1->ajouterChoix(c);
    c = new Choix("Laisser Elias passer le premier.",
        "Elias passe en grommelant. Adam le suit. Personne ne remarque qu'Adam tremble.");
    c->ajouterConsequence(new ConsequenceRelation("Adam", "Elias", -1));
    c->ajouterConsequence(new ConsequenceDrapeau("adam_recule"));
    s1->ajouterChoix(c);
    s1->heure = "0h15";
    s1->lieu = this->trouverLieu("couloirB");
    s1->decisif = true;
    ch->ajouterScene(s1);

    Scene* s2 = new Scene("Scène 2 — Le Tableau principal", "Maya",
        "Dans le local technique de l'aile B, le tableau électrique principal. Pour rallumer l'aile et lire "
        "les bandes d'origine, il faut relancer le réseau.\n\n"
        "La grande poignée rouge du disjoncteur général est à portée de main.");
    s2->ajouterVariante("mort_Adam",
        "Derrière eux, sous la porte, le corps d'Adam. Personne n'ose se retourner.");
    s2->ajouterVariante("passage_restaure",
        "La voix d'Iris, dans sa tête : « Ne coupez jamais le disjoncteur général. »");
    s2->ajouterVariante("elias_avoue",
        "Elias s'approche, nerveux : « Iris disait que ce tableau chauffait. Qu'il ne fallait pas y toucher. »");
    c = new Choix("Couper le disjoncteur général pour relancer le réseau.",
        "Maya tire la grande poignée rouge. Le réseau redémarre dans un grondement.");
    ConsequenceSurvie* mortMaya = new ConsequenceSurvie("Maya",
        "Mais les batteries de secours, reliées au tableau, se déchargent d'un coup. Un arc "
        "électrique jaillit et projette Maya contre le mur. Quand la lumière revient, elle "
        "ne bouge plus. Les 47 secondes qu'elle avait effacées disaient exactement ça : "
        "« Ne coupez jamais le disjoncteur général. »",
        "Sa main se fige. Elle se souvient de l'avertissement d'Iris et relâche la poignée "
        "à mi-course. Une seconde plus tard, le tableau crache une gerbe d'étincelles là "
        "où elle se tenait.",
        "Maya fait confiance aux preuves, pas aux gens. Alors, quand un enregistrement la "
        "dérangeait, elle l'a fait disparaître, et avec lui les derniers mots d'Iris : « Ne "
        "coupez jamais le disjoncteur général. » Plus tard, devant le tableau principal, elle "
        "a fait ce que n'importe quelle technicienne aurait fait : elle a tiré la grande "
        "poignée rouge. Une seule chose pouvait la sauver : qu'Elias répète enfin "
        "l'avertissement qu'Iris lui avait confié, ou que les 47 secondes soient rendues au "
        "groupe.",
        "Effacer ce qui nous dérange ne le fait pas disparaître : on perd seulement le "
        "droit d'en être prévenu. Et se taire, comme Elias, c'est parfois laisser quelqu'un "
        "marcher vers le danger. Qu'avez-vous effacé, vous, pour ne plus avoir à y penser ?");
    mortMaya->ajouterDanger("maya_supprime");
    mortMaya->ajouterDanger("maya_efface");
    mortMaya->ajouterProtection("elias_avoue");
    mortMaya->ajouterProtection("passage_restaure");
    c->ajouterConsequence(mortMaya);
    c->ajouterConsequence(new ConsequenceDrapeau("aile_eclairee"));
    s2->ajouterChoix(c);
    c = new Choix("Rebrancher seulement l'aile B, câble par câble.",
        "C'est long. Ses doigts tremblent. Mais au bout de vingt minutes, une ampoule "
        "s'allume au fond du couloir, puis une autre.");
    c->ajouterConsequence(new ConsequenceDrapeau("aile_eclairee"));
    c->ajouterConsequence(new ConsequenceDrapeau("maya_prudente"));
    s2->ajouterChoix(c);
    c = new Choix("Laisser l'aile dans le noir et avancer à la lampe.",
        "Ils avancent à la lampe torche. Les ombres bougent avec eux.");
    c->ajouterConsequence(new ConsequenceDrapeau("aile_noire"));
    s2->ajouterChoix(c);
    s2->heure = "0h40";
    s2->lieu = this->trouverLieu("aileB");
    s2->decisif = true;
    ch->ajouterScene(s2);

    SceneCode* s3 = new SceneCode("Scène 3 — Ce que nous avons enterré", "Nora",
        "La cabine d'enregistrement où Iris travaillait. Sur la face intérieure de la porte, "
        "des griffures. Dans le sol, une trappe ouverte.\n\n"
        "Dans le coffret, un carnet. L'écriture d'Iris :\n"
        "« 23h52. Je suis sortie par la trappe. Personne n'est venu me chercher. Je les ai "
        "entendus parler de moi comme si j'étais morte. Alors je le serai. »\n\n"
        "Iris n'est pas morte cette nuit-là. Elle est partie. Et ils l'ont laissée partir.",
        "2347",
        "Dans la cabine d'Iris, un coffret métallique fermé par un code à 4 chiffres. "
        "Gravé sur le couvercle : « L'heure où la porte s'est refermée. »",
        "l'aile B a été scellée à 23h47.",
        8,
        "Le coffret reste fermé. Ce qu'Iris y a laissé restera avec elle.",
        "coffret_ferme");
    s3->ajouterIndiceAide("rapport");
    s3->ajouterIndiceAide("reconstitution");
    s3->ajouterVariante("mort_Adam", "Adam n'est plus là pour l'entendre.");
    s3->ajouterVariante("mort_Maya", "Maya, elle, ne saura jamais ce qu'il contenait.");
    s3->ajouterVariante("trappe_trouvee",
        "Sam reconnaît la trappe : B-7, la même que sous la chambre d'écho.");
    s3->ajouterVariante("reconstitution",
        "Tout concorde avec la reconstitution : 23h47, la porte se ferme. 23h52, Iris sort.");
    s3->ajouterVariante("aile_noire",
        "Dans le noir, ils ont failli passer à côté du carnet.");
    c = new Choix("Lire le carnet à voix haute.",
        "Nora lit chaque page. Personne ne l'interrompt. À la fin, Sam pleure en silence.");
    c->ajouterConsequence(new ConsequenceIndice(Indice("carnet", "Le carnet d'Iris",
        "« 23h52. Je suis sortie par la trappe. Personne n'est venu me chercher. »",
        "Le carnet d'Iris, trouvé dans le coffret de sa cabine. Dernière entrée : « 23h52. Je suis sortie par la trappe. Personne n'est venu me chercher. Je les ai entendus parler de moi comme si j'étais morte. » Iris n'est pas morte cette nuit-là : elle est partie.")));
    c->ajouterConsequence(new ConsequenceRelation("Nora", "Sam", 1));
    c->ajouterConsequence(new ConsequenceDrapeau("carnet_lu"));
    s3->ajouterChoix(c);
    c = new Choix("Garder le carnet pour elle.",
        "Nora glisse le carnet sous son pull. « Il n'y a rien d'intéressant. » Encore un secret.");
    c->ajouterConsequence(new ConsequenceIndice(Indice("carnet", "Le carnet d'Iris",
        "Nora est la seule à l'avoir lu.",
        "Le carnet d'Iris, trouvé dans le coffret de sa cabine. Dernière entrée : « 23h52. Je suis sortie par la trappe. Personne n'est venu me chercher. Je les ai entendus parler de moi comme si j'étais morte. » Iris n'est pas morte cette nuit-là : elle est partie.")));
    c->ajouterConsequence(new ConsequenceDrapeau("carnet_garde"));
    s3->ajouterChoix(c);
    c = new Choix("Brûler le carnet.",
        "Le briquet. Les pages qui se tordent. « Certaines choses doivent rester enterrées. »");
    c->ajouterConsequence(new ConsequenceDrapeau("carnet_brule"));
    s3->ajouterChoix(c);
    s3->heure = "1h20";
    s3->lieu = this->trouverLieu("cabineIris");
    s3->decisif = true;
    ch->ajouterScene(s3);

    return ch;
}
