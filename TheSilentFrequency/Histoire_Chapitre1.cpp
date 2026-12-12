#include <iostream>
#include <string>
#include "GestionnaireHistoire.h"
#include "ConsequenceRelation.h"
#include "ConsequenceIndice.h"
#include "ConsequenceDrapeau.h"
#include "ConsequenceSecret.h"
#include "ConsequenceSurvie.h"
using namespace std;

Chapitre* GestionnaireHistoire::creerChapitre1() {
    Chapitre* ch = new Chapitre(1, "L'INVITATION",
        "Samedi soir, 20 heures. Trois ans jour pour jour après la disparition d'Iris.\n\n"
        "La Station 17 se dresse au bout d'un chemin forestier défoncé : un bâtiment de "
        "béton gris, une antenne rouillée sur le toit, des fenêtres noires. Autrefois, "
        "elle diffusait la radio de toute la vallée. Depuis la nuit de l'Echo Protocol, "
        "plus personne n'y est entré : le propriétaire a fait poser des chaînes sur le "
        "portail et l'aile B a été condamnée.\n\n"
        "Ce soir, les chaînes sont par terre. Le portail est ouvert. Et la lumière du "
        "hall est allumée.\n\n"
        "Cinq voitures se garent l'une après l'autre. Nora, Adam, Maya, Elias et Sam en "
        "descendent sans un mot. Chacun s'était juré de ne pas venir. Ils sont tous là.\n\n"
        "Dans ce chapitre : découvrir qui les a fait revenir, et pourquoi.");
    ch->horaire = "Samedi, de 20h00 à 21h40";

    Scene* s1 = new Scene("Scène 1 — L'Arrivée", "Nora",
        "Nora entre la première. Le hall sent la poussière et le métal froid.\n\n"
        "Sur le comptoir de l'accueil, un vieux lecteur de cassettes. Une note y est collée :\n"
        "« Avant de chercher la vérité, demandez-vous pourquoi vous avez oublié. »\n\n"
        "Elle appuie sur lecture. Ce sont leurs voix, à tous les cinq. Ils parlent de "
        "« laisser quelqu'un derrière ». L'enregistrement s'arrête avant le nom.\n\n"
        "La porte s'ouvre derrière elle. Les autres arrivent.");
    Choix* c = new Choix("Faire écouter l'enregistrement à tout le monde.",
        "Nora rembobine et appuie sur lecture. Personne ne parle. Adam devient livide.");
    c->ajouterConsequence(new ConsequenceRelation("Nora", "Maya", 1));
    c->ajouterConsequence(new ConsequenceRelation("Nora", "Sam", 1));
    c->ajouterConsequence(new ConsequenceIndice(Indice("cassette", "Cassette de l'accueil",
        "Les cinq voix parlent de « laisser quelqu'un derrière ».",
        "Un vieux lecteur posé sur le comptoir de l'accueil, avec une note : « Avant de chercher la vérité, demandez-vous pourquoi vous avez oublié. » On y entend les cinq amis, il y a trois ans, parler de « laisser quelqu'un derrière ». L'enregistrement s'arrête juste avant le nom. Quelqu'un l'a posé là exprès pour qu'ils le trouvent.")));
    c->ajouterConsequence(new ConsequenceDrapeau("nora_partage_cassette"));
    s1->ajouterChoix(c);
    c = new Choix("Dire qu'elle n'a rien trouvé.",
        "Nora glisse la cassette dans sa poche. « Rien. Juste de la poussière. »");
    c->ajouterConsequence(new ConsequenceIndice(Indice("cassette", "Cassette de l'accueil",
        "Les cinq voix parlent de « laisser quelqu'un derrière ». Nora est la seule à l'avoir entendue.",
        "Un vieux lecteur posé sur le comptoir de l'accueil, avec une note : « Avant de chercher la vérité, demandez-vous pourquoi vous avez oublié. » On y entend les cinq amis, il y a trois ans, parler de « laisser quelqu'un derrière ». L'enregistrement s'arrête juste avant le nom. Quelqu'un l'a posé là exprès pour qu'ils le trouvent.")));
    c->ajouterConsequence(new ConsequenceDrapeau("nora_cache_cassette"));
    s1->ajouterChoix(c);
    c = new Choix("Prendre Adam à part.",
        "« Tu reconnais ces voix ? » Adam secoue la tête trop vite. « Non. Aucune idée. » "
        "Il ment. Nora en est presque sûre.");
    c->ajouterConsequence(new ConsequenceRelation("Nora", "Adam", -1));
    c->ajouterConsequence(new ConsequenceIndice(Indice("cassette", "Cassette de l'accueil",
        "Les cinq voix parlent de « laisser quelqu'un derrière ». Adam a nié les reconnaître.",
        "Un vieux lecteur posé sur le comptoir de l'accueil, avec une note : « Avant de chercher la vérité, demandez-vous pourquoi vous avez oublié. » On y entend les cinq amis, il y a trois ans, parler de « laisser quelqu'un derrière ». L'enregistrement s'arrête juste avant le nom. Quelqu'un l'a posé là exprès pour qu'ils le trouvent.")));
    c->ajouterConsequence(new ConsequenceDrapeau("nora_confronte_adam"));
    s1->ajouterChoix(c);
    s1->heure = "20h05";
    s1->lieu = this->trouverLieu("hall");
    ch->ajouterScene(s1);

    Scene* s2 = new Scene("Scène 2 — La Salle de contrôle", "Maya",
        "Maya pose la main sur la console principale. Elle est tiède. Quelqu'un l'a allumée "
        "il y a peu.\n\n"
        "Sur le vieil ordinateur, un dossier d'archives. Un fichier attire son regard : "
        "SESSION_06_FINAL.wav. Leur dernière séance, il y a trois ans.\n\n"
        "Elle lance la lecture. Une voix, noyée dans le souffle :\n"
        "« Si quelqu'un entend encore ceci... ne laissez pas Adam ouvrir la porte. »");
    s2->ajouterVariante("nora_partage_cassette",
        "Les voix de la cassette de Nora résonnent encore dans sa tête. Cette fois, c'est un nom précis.");
    s2->ajouterVariante("nora_cache_cassette",
        "Nora a dit n'avoir rien trouvé. Pourtant elle évite le regard de Maya depuis tout à l'heure.");
    c = new Choix("Faire écouter le fichier au groupe.",
        "Tous les regards se tournent vers Adam. « C'est absurde », dit-il. Personne ne répond.");
    c->ajouterConsequence(new ConsequenceRelation("Maya", "Adam", -1));
    c->ajouterConsequence(new ConsequenceRelation("Maya", "Nora", 1));
    c->ajouterConsequence(new ConsequenceIndice(Indice("session06", "Fichier SESSION_06_FINAL",
        "« Ne laissez pas Adam ouvrir la porte. » Tout le groupe l'a entendu.",
        "Le dernier fichier enregistré pendant le projet Echo Protocol, la nuit de la disparition. Une voix noyée dans le souffle avertit : « Si quelqu'un entend encore ceci... ne laissez pas Adam ouvrir la porte. » Quelle porte ? Et pourquoi Adam ?")));
    c->ajouterConsequence(new ConsequenceDrapeau("maya_partage_fichier"));
    s2->ajouterChoix(c);
    c = new Choix("Copier le fichier en secret.",
        "Maya branche sa clé USB. Copie terminée. Elle referme le dossier avant que quelqu'un n'approche.");
    c->ajouterConsequence(new ConsequenceIndice(Indice("session06", "Copie de SESSION_06_FINAL",
        "« Ne laissez pas Adam ouvrir la porte. » Seule Maya possède cette copie.",
        "Le dernier fichier enregistré pendant le projet Echo Protocol, la nuit de la disparition. Une voix noyée dans le souffle avertit : « Si quelqu'un entend encore ceci... ne laissez pas Adam ouvrir la porte. » Quelle porte ? Et pourquoi Adam ?")));
    c->ajouterConsequence(new ConsequenceDrapeau("maya_copie"));
    c->ajouterConsequence(new ConsequenceDrapeau("preuve_technique"));
    s2->ajouterChoix(c);
    c = new Choix("Supprimer le fichier.",
        "Un enregistrement abîmé, sorti de son contexte. Cela ne ferait que les monter les uns "
        "contre les autres. Maya appuie sur Suppr. Le fichier disparaît.");
    c->ajouterConsequence(new ConsequenceDrapeau("maya_supprime"));
    s2->ajouterChoix(c);
    s2->heure = "20h20";
    s2->lieu = this->trouverLieu("controle");
    s2->decisif = true;
    ch->ajouterScene(s2);

    Scene* s3 = new Scene("Scène 3 — L'Avertissement", "Adam",
        "Adam s'éloigne dans le couloir qui mène au local d'urgence. Il a besoin d'air.\n\n"
        "Sur un panneau électrique éventré, une photo est scotchée : eux six, souriants. Iris au milieu.\n"
        "Au dos, quelqu'un a écrit : « Tu aurais dû ouvrir la porte. »\n\n"
        "Il se souvient d'avoir abaissé le levier d'isolement cette nuit-là. Il ne se souvient pas "
        "s'il restait quelqu'un à l'intérieur.\n\n"
        "Un téléphone sonne. Il décroche. C'est sa propre voix :\n"
        "« Ne recommence pas ce que tu as fait cette nuit-là. »");
    s3->ajouterVariante("maya_partage_fichier",
        "Depuis que Maya a fait écouter ce fichier, les autres le regardent comme un suspect.");
    s3->ajouterVariante("nora_confronte_adam",
        "Les questions de Nora tournent encore dans sa tête. Elle sait qu'il a menti.");
    c = new Choix("Tout raconter aux autres.",
        "Adam revient dans le hall. « C'est moi qui ai activé l'isolement, cette nuit-là. "
        "Je ne sais pas si quelqu'un était encore dedans. » Le silence est lourd. Mais il a parlé.");
    c->ajouterConsequence(new ConsequenceSecret("Adam"));
    c->ajouterConsequence(new ConsequenceRelation("Adam", "Nora", 1));
    c->ajouterConsequence(new ConsequenceRelation("Adam", "Sam", 1));
    c->ajouterConsequence(new ConsequenceRelation("Adam", "Maya", 1));
    c->ajouterConsequence(new ConsequenceDrapeau("adam_avoue"));
    s3->ajouterChoix(c);
    c = new Choix("Faire comme si de rien n'était.",
        "Adam raccroche, arrache la photo et la fourre dans sa veste. Quand il revient, il sourit. "
        "« Rien à signaler. »");
    c->ajouterConsequence(new ConsequenceDrapeau("adam_cache"));
    s3->ajouterChoix(c);
    c = new Choix("Examiner le panneau d'urgence.",
        "Derrière le panneau, un rapport de maintenance jauni : « Isolement manuel de l'aile B "
        "à 23h47. Réouverture : jamais enregistrée. »");
    c->ajouterConsequence(new ConsequenceIndice(Indice("rapport", "Rapport de maintenance",
        "L'aile B a été isolée manuellement à 23h47. Aucune réouverture n'a été enregistrée.",
        "Un rapport jauni caché derrière le panneau du local d'urgence. L'aile B a été isolée à la main à 23h47, la nuit de la disparition, et n'a jamais été rouverte. Une note technique précise aussi qu'après une surcharge, la porte de l'aile B peut retomber toute seule.")));
    c->ajouterConsequence(new ConsequenceDrapeau("adam_rapport"));
    c->ajouterConsequence(new ConsequenceDrapeau("preuve_technique"));
    s3->ajouterChoix(c);
    s3->heure = "20h35";
    s3->lieu = this->trouverLieu("urgence");
    s3->decisif = true;
    ch->ajouterScene(s3);

    Scene* s4 = new Scene("Scène 4 — Les Archives", "Elias",
        "Elias force une armoire métallique dans la salle des archives. Des dossiers du projet "
        "Echo Protocol.\n\n"
        "Cinq déclarations signées, une par survivant. Chacune raconte la dernière nuit "
        "différemment. Pourtant, toutes mentionnent une sixième personne censée être absente : Iris.\n\n"
        "En dessous, un avis d'urgence daté d'il y a trois ans. Signé de sa main. "
        "Il se souvient de l'avoir lu. Pas de l'avoir signé.");
    s4->ajouterVariante("adam_avoue",
        "Adam a avoué pour le levier. Elias se demande ce que les autres n'ont pas encore avoué.");
    c = new Choix("Lire les cinq déclarations.",
        "Les cinq textes disent la même chose : « Nous avons tous quitté la station à 23h30. » "
        "Mot pour mot. Comme si quelqu'un avait corrigé chaque version.");
    c->ajouterConsequence(new ConsequenceIndice(Indice("chronologie", "Les cinq déclarations",
        "Toutes affirment un départ à 23h30, avec exactement les mêmes mots.",
        "Les déclarations signées par les cinq survivants après l'enquête. Elles affirment toutes : « Nous avons tous quitté la station à 23h30. » Mot pour mot, avec les mêmes tournures. Des témoins ne racontent jamais une nuit de la même façon : quelqu'un a réécrit ces textes.")));
    c->ajouterConsequence(new ConsequenceDrapeau("chronologie_trouvee"));
    c->ajouterConsequence(new ConsequenceDrapeau("preuve_technique"));
    c->groupe = "declarations";
    s4->ajouterChoix(c);
    c = new Choix("Relire sa propre déclaration.",
        "Une ligne raturée, encore lisible : « Iris m'a dit que la console allait lâcher. » "
        "Elias referme le dossier. Il s'en souvient, maintenant. Il ne l'avait pas crue.");
    c->ajouterConsequence(new ConsequenceIndice(Indice("avertissement", "La ligne raturée d'Elias",
        "Iris avait prévenu Elias que la console allait lâcher.",
        "Dans la déclaration d'Elias, une ligne raturée reste lisible : « Iris m'a dit que la console allait lâcher. » Iris avait vu le danger venir. Elias ne l'avait pas crue, et il l'a effacé de sa déclaration comme de sa mémoire.")));
    c->ajouterConsequence(new ConsequenceSecret("Elias"));
    c->ajouterConsequence(new ConsequenceDrapeau("elias_avertissement"));
    c->groupe = "declarations";
    s4->ajouterChoix(c);
    c = new Choix("Chercher la déclaration d'Iris.",
        "La chemise au nom d'Iris est vide. Au dos, quelqu'un a dessiné au crayon le plan "
        "d'un passage de maintenance, avec une flèche vers la sortie.");
    c->ajouterConsequence(new ConsequenceIndice(Indice("dossier_iris", "Le dossier vide d'Iris",
        "Pas de déclaration. Seulement un plan du passage de maintenance.",
        "La chemise au nom d'Iris ne contient aucune déclaration. Au dos, un plan dessiné au crayon montre un passage de maintenance, avec une flèche vers la sortie. Pourquoi Iris aurait-elle eu besoin d'un chemin pour sortir de la station ?")));
    c->ajouterConsequence(new ConsequenceDrapeau("dossier_iris"));
    c->ajouterConsequence(new ConsequenceDrapeau("preuve_technique"));
    s4->ajouterChoix(c);

    Scene* s5 = new Scene("Scène 5 — Trois coups", "Sam",
        "Sam est seule dans le couloir B. Trois coups, derrière une porte scellée.\n"
        "Silence.\n"
        "Trois coups encore.\n\n"
        "Elle connaît ce rythme. Elle l'a entendu il y a trois ans. Elle pose la main "
        "sur le métal glacé.\n\n"
        "Un murmure : « Sam... tu m'entends ? »");
    s5->ajouterVariante("adam_avoue",
        "Adam a parlé d'une porte qu'il avait scellée. Est-ce celle-ci ?");
    c = new Choix("Ouvrir la porte.",
        "Le loquet cède. Un placard technique, vide. Un haut-parleur grésille au plafond. "
        "Par terre, un bracelet tressé bleu et blanc. Celui d'Iris.");
    c->ajouterConsequence(new ConsequenceIndice(Indice("bracelet", "Le bracelet d'Iris",
        "Trouvé derrière la porte du couloir B, sous un haut-parleur.",
        "Un bracelet tressé bleu et blanc : celui qu'Iris portait toujours. Il était par terre, dans un placard technique du couloir B, sous un haut-parleur qui grésille. S'il était là depuis trois ans, quelqu'un l'aurait vu. Quelqu'un l'a peut-être déposé récemment.")));
    c->ajouterConsequence(new ConsequenceDrapeau("sam_objet"));
    s5->ajouterChoix(c);
    c = new Choix("Appeler les autres.",
        "Nora et Adam accourent depuis le hall. Elias arrive en dernier, des archives, les bras croisés. « C'est un "
        "enregistrement, Sam. Rien d'autre. » Les coups ont cessé.");
    c->ajouterConsequence(new ConsequenceRelation("Sam", "Nora", 1));
    c->ajouterConsequence(new ConsequenceRelation("Sam", "Adam", 1));
    c->ajouterConsequence(new ConsequenceRelation("Sam", "Elias", -1));
    c->ajouterConsequence(new ConsequenceDrapeau("sam_partage_coups"));
    s5->ajouterChoix(c);
    c = new Choix("S'éloigner.",
        "Ce n'est qu'un enregistrement. Comme la dernière fois. Sam recule. "
        "Dans son dos, trois coups. Puis plus rien.");
    c->ajouterConsequence(new ConsequenceDrapeau("sam_ignore"));
    s5->ajouterChoix(c);

    s4->resume = "Il part fouiller les archives du projet : documents, déclarations signées.";
    s5->resume = "Elle reste seule dans le couloir B, près des portes scellées. Elle a entendu un bruit.";
    s5->delai = 10;
    s5->choixParDefaut = 3;
    s4->heure = "20h55";
    s4->lieu = this->trouverLieu("archives");
    s4->exploration = true;
    s5->heure = "20h55";
    s5->lieu = this->trouverLieu("couloirB");
    ch->ajouterSceneAuChoix(s4, s5);

    Scene* s6 = new Scene("Scène 6 — La Première Transmission", "Nora",
        "Les cinq se retrouvent dans la salle de contrôle. Le système de diffusion s'allume seul.\n\n"
        "Leurs voix, encore. Mais ils parlent de cette nuit-ci.\n"
        "Nora : « On aurait dû la laisser partir. »\n"
        "Adam : « Elle n'aurait jamais dû revenir. »\n"
        "Maya : « Ce n'était pas un accident. »\n\n"
        "Le son se coupe. Sur l'écran :\n\n"
        "   TRANSMISSION ENTRANTE — SESSION 07\n"
        "   ARCHIVE RÉCUPÉRÉE\n"
        "   ELLE N'A JAMAIS ÉTÉ SEULE.");
    s6->ajouterVariante("nora_cache_cassette",
        "La cassette pèse dans la poche de Nora. Elle aurait peut-être dû en parler.");
    s6->ajouterVariante("maya_supprime",
        "Maya est livide. Elle reconnaît le souffle de l'enregistrement : c'est le fichier qu'elle a supprimé.");
    s6->ajouterVariante("maya_copie",
        "Maya serre une clé USB dans sa main, sans rien dire.");
    s6->ajouterVariante("adam_avoue",
        "Adam ne baisse pas les yeux. Il a déjà dit ce qu'il savait.");
    s6->ajouterVariante("sam_objet",
        "Sam fait tourner le bracelet d'Iris autour de son poignet.");
    c = new Choix("Accuser Adam.",
        "« Toi. Tu sais ce qui s'est passé. » Adam recule d'un pas, comme si on l'avait frappé.");
    c->ajouterConsequence(new ConsequenceRelation("Nora", "Adam", -2));
    c->ajouterConsequence(new ConsequenceDrapeau("final_accusation"));
    s6->ajouterChoix(c);
    c = new Choix("Exiger que chacun révèle ses secrets.",
        "« Ça suffit. Chacun de nous cache quelque chose. On le dit maintenant, ou on ne sort pas d'ici. »");
    c->ajouterConsequence(new ConsequenceRelation("Nora", "Elias", -1));
    c->ajouterConsequence(new ConsequenceDrapeau("final_confrontation"));
    s6->ajouterChoix(c);
    c = new Choix("Proposer d'explorer l'aile d'enregistrement scellée.",
        "« Les preuves sont là-bas. Pas dans nos souvenirs. » Après un long silence, les autres acquiescent.",
        "preuve_technique");
    c->ajouterConsequence(new ConsequenceDrapeau("final_enquete"));
    s6->ajouterChoix(c);
    c = new Choix("Quitter la station.",
        "Nora marche jusqu'à l'entrée et tire la poignée. Verrouillée. De l'extérieur.");
    c->ajouterConsequence(new ConsequenceDrapeau("final_depart"));
    s6->ajouterChoix(c);
    s6->heure = "21h30";
    s6->lieu = this->trouverLieu("controle");
    s6->decisif = true;
    ch->ajouterScene(s6);

    return ch;
}

