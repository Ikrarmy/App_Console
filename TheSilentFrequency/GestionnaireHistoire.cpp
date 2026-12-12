#include <iostream>
#include <string>
#include <vector>
#include "GestionnaireHistoire.h"
#include "Console.h"
#include "ConsequenceRelation.h"
#include "ConsequenceIndice.h"
#include "ConsequenceDrapeau.h"
#include "ConsequenceSecret.h"
#include "ConsequenceSurvie.h"
using namespace std;

GestionnaireHistoire::GestionnaireHistoire() {
    this->creerLieux();
    this->chapitres.push_back(this->creerChapitre1());
    this->chapitres.push_back(this->creerChapitre2());
    this->chapitres.push_back(this->creerChapitre3());
    this->chapitres.push_back(this->creerChapitre4());
    this->chapitres.push_back(this->creerChapitre5());
}

GestionnaireHistoire::~GestionnaireHistoire() {
    for (Chapitre* c : this->chapitres)
        delete c;
    for (Lieu* l : this->lieux)
        delete l;
}

void GestionnaireHistoire::creerPersonnages(EtatPartie& etat) const {
    etat.ajouterPersonnage(new PersonnageJouable("Nora", true, "L'Observatrice",
        "Curieuse, observatrice et têtue. Elle prend des notes sur tout.",
        "Découvrir ce qui est arrivé à Iris.",
        "Elle a modifié la chronologie du rapport d'incident pour faire croire que tout le monde était parti avant l'accident.",
        "Elle pense que la vérité compte plus que ses conséquences.",
        "Le rapport officiel dit que tout le monde a quitté la station à 23h30. C'est Nora "
        "qui a écrit cette heure-là. Elle savait que la porte s'était refermée à 23h47, avec "
        "Iris derrière. En avançant l'heure de dix-sept minutes, elle a fait disparaître la "
        "seule question qui comptait : pourquoi personne n'est allé voir."));
    etat.ajouterPersonnage(new PersonnageJouable("Adam", false, "Le Protecteur",
        "Protecteur, sûr de lui, parfois autoritaire.",
        "Faire sortir tout le monde de la station sain et sauf.",
        "C'est lui qui a déclenché l'isolement d'urgence qui a scellé l'aile d'enregistrement.",
        "Il ne supporte pas d'être responsable de ce qu'il n'a pas compris.",
        "Cette nuit-là, une alarme a retenti dans l'aile B. Adam a cru à une fuite électrique "
        "et a tiré le levier d'isolement pour protéger les autres. La porte d'acier s'est "
        "refermée à 23h47. Il n'a pas vérifié qui restait derrière. Depuis, il protège tout le "
        "monde, sauf de ce qu'il a fait."));
    etat.ajouterPersonnage(new PersonnageJouable("Maya", true, "La Technicienne",
        "Analytique, sarcastique et indépendante. Elle comprend les machines.",
        "Comprendre les enregistrements et le matériel de la station.",
        "Elle a coupé un passage de l'archive audio où l'on entendait la voix d'Iris, en le prenant pour un parasite.",
        "Elle fait plus confiance aux preuves qu'aux gens, même aux preuves truquées.",
        "En nettoyant l'archive de la séance 06, Maya a coupé 47 secondes de parasites. Ce "
        "n'étaient pas des parasites : c'était Iris, qui appelait à l'aide et répétait de ne "
        "jamais couper le disjoncteur général. Maya a cru à un bruit. Elle a effacé la seule "
        "preuve qu'Iris était encore là."));
    etat.ajouterPersonnage(new PersonnageJouable("Elias", false, "Le Sceptique",
        "Rationnel, méfiant, sur la défensive.",
        "Prouver que tout s'explique et quitter la station.",
        "Iris l'avait prévenu du danger avant l'incident. Il ne l'a pas crue.",
        "Il refuse d'admettre qu'il a eu tort.",
        "Quelques jours avant la séance 06, Iris lui a confié que le tableau électrique de "
        "l'aile B chauffait, et qu'il ne fallait jamais couper le disjoncteur général. Elias a "
        "ri. Il lui a dit qu'elle se faisait des films. Après sa disparition, il s'est souvenu "
        "de cette conversation chaque nuit. Il n'en a jamais parlé."));
    etat.ajouterPersonnage(new PersonnageJouable("Sam", true, "L'Oubliée",
        "Discrète, sensible et renfermée. Elle remarque ce que les autres ne voient pas.",
        "Retrouver ses souvenirs perdus.",
        "Elle a entendu Iris frapper depuis l'aile scellée, mais s'est persuadée de l'avoir imaginé.",
        "Elle fuit les conflits et enfouit les souvenirs gênants.",
        "Après 23h47, pendant que les autres rejoignaient les voitures, Sam est retournée "
        "chercher son sac. Dans le couloir B, elle a entendu trois coups contre la porte "
        "d'acier. Trois, puis trois encore. Elle s'est dit que c'était une bande qui tournait. "
        "Elle est partie. Elle s'en est persuadée si fort qu'elle a fini par l'oublier."));
    etat.ajouterPersonnage(new Personnage("Iris",
        "Celle qui n'est jamais revenue.\n"
        "  Elle riait trop fort, chantait faux, et croyait que les murs gardaient les voix "
        "de ceux qui les avaient aimés. Une nuit, il y a trois ans, la station a gardé la "
        "sienne. Depuis, cinq personnes portent un silence qui a son prénom.\n"
        "  On dit que les disparus se taisent. Iris, elle, n'a jamais cessé d'émettre.", true));

    etat.ajouterRelation("Nora", "Adam", 2);
    etat.ajouterRelation("Nora", "Maya", 3);
    etat.ajouterRelation("Nora", "Elias", -1);
    etat.ajouterRelation("Nora", "Sam", 1);
    etat.ajouterRelation("Adam", "Maya", -2);
    etat.ajouterRelation("Adam", "Elias", 1);
    etat.ajouterRelation("Adam", "Sam", 2);
    etat.ajouterRelation("Maya", "Elias", 1);
    etat.ajouterRelation("Maya", "Sam", 0);
    etat.ajouterRelation("Elias", "Sam", -2);
}

void GestionnaireHistoire::conclureChapitre(int numero, EtatPartie& etat) const {
    if (numero == 1) this->conclureChapitre1(etat);
    else if (numero == 3) this->conclureChapitre3(etat);
    else if (numero == 4) this->conclureChapitre4(etat);
    else if (numero == 5) this->conclureChapitre5(etat);
    else Console::titre("FIN DU CHAPITRE " + to_string(numero));
}

void GestionnaireHistoire::conclureChapitre1(EtatPartie& etat) const {
    int partages = 0;
    if (etat.aDrapeau("nora_partage_cassette")) partages++;
    if (etat.aDrapeau("maya_partage_fichier")) partages++;
    if (etat.aDrapeau("adam_avoue")) partages++;
    if (etat.aDrapeau("sam_partage_coups")) partages++;

    string issue;
    if (etat.aDrapeau("final_enquete"))
        issue = "enquete";
    else if (etat.aDrapeau("final_accusation"))
        issue = "accusation";
    else if (partages >= 2)
        issue = "confrontation";
    else
        issue = "accusation";

    Console::titre("FIN DU CHAPITRE 1");
    if (issue == "enquete") {
        Console::ecrireLent("ISSUE : L'ENQUÊTE\n\n"
            "Le groupe rassemble ce qu'il a trouvé. Les pièces ne s'emboîtent pas encore, mais elles "
            "pointent toutes dans la même direction : l'aile B, scellée depuis trois ans.\n"
            "Adam prend une lampe. Maya récupère un tournevis. Personne ne veut passer en premier.");
        etat.ajouterDrapeau("ch1_issue_enquete");
    } else if (issue == "confrontation") {
        Console::ecrireLent("ISSUE : LA CONFRONTATION\n\n"
            "Assis en cercle sur le sol froid, ils comparent leurs souvenirs. Rien ne concorde. "
            "Les heures, les lieux, les phrases : chaque version contredit les autres.\n"
            "Pour la première fois, ils se demandent si quelqu'un ment... ou si tout le monde se trompe.");
        etat.ajouterDrapeau("ch1_issue_confrontation");
    } else {
        Console::ecrireLent("ISSUE : L'ACCUSATION\n\n"
            "Tous les regards convergent vers Adam. Il nie, crie, puis se tait. Elias se place "
            "devant la porte. Maya s'éloigne de lui.\n"
            "Le groupe est divisé avant même d'avoir commencé à chercher.");
        etat.ajouterDrapeau("ch1_issue_accusation");
    }
    cout << '\n';
    Console::ecrireLent("Quelque part dans la station, une bande magnétique se remet à tourner.");
}

void GestionnaireHistoire::conclureChapitre3(EtatPartie& etat) const {
    Console::titre("FIN DU CHAPITRE 3");
    if (etat.aDrapeau("nora_cache_cassette")) {
        Console::ecrire("Maya n'oubliera pas la cassette cachée.");
        ConsequenceRelation rupture("Nora", "Maya", -2);
        rupture.appliquer(etat);
        cout << '\n';
        etat.ajouterEcho(Echo("Maya a cessé de faire confiance à Nora",
            "Chapitre 1 — Nora a caché la cassette de l'accueil et a dit n'avoir rien trouvé.",
            "Chapitre 3 — Maya a trouvé la cassette dans le sac de Nora. Entre elles, "
            "quelque chose s'est cassé ce soir-là.", false));
    }
    if (etat.aDrapeau("adam_force"))
        Console::ecrireLent("La porte de l'aile B est entrouverte. Le mécanisme fait un bruit inquiétant.");
    else
        Console::ecrireLent("La porte de l'aile B attend. Après minuit, ils entreront.");
}

void GestionnaireHistoire::conclureChapitre4(EtatPartie& etat) const {
    Console::titre("FIN DU CHAPITRE 4");
    int survivants = etat.compterSurvivants();
    if (survivants == 5)
        Console::ecrireLent("Ils sont toujours cinq. Pour l'instant.");
    else
        Console::ecrireLent("Ils sont entrés à cinq dans l'aile B. Ils en sortent à "
                            + to_string(survivants) + ".");
    if (etat.aDrapeau("coffret_ferme")) {
        etat.ajouterEcho(Echo("Le coffret d'Iris est resté fermé",
            "Chapitre 4 — Nora n'a pas trouvé le code : l'heure où la porte s'est refermée, "
            "23h47. Elle était écrite dans le rapport de maintenance (chapitre 1) et dans "
            "la reconstitution (chapitre 3).",
            "Le carnet d'Iris n'a jamais été lu. Sans lui, la vérité complète était impossible.", false));
    }
    if (etat.aDrapeau("carnet_brule")) {
        etat.ajouterEcho(Echo("La preuve a disparu",
            "Chapitre 4 — Nora a brûlé le carnet d'Iris.",
            "Plus rien ne prouvait qu'Iris était sortie vivante. La vérité complète était "
            "devenue impossible.", false));
    }
}

void GestionnaireHistoire::conclureChapitre5(EtatPartie& etat) const {
    int secrets = etat.compterSecretsRevelees();
    int survivants = etat.compterSurvivants();
    bool signalVivant = etat.aDrapeau("signal_repondu") || etat.aDrapeau("signal_enregistre");
    bool carnet = etat.aDrapeau("carnet_lu") || etat.aDrapeau("carnet_garde");

    if (etat.aDrapeau("signal_perdu")) {
        etat.ajouterEcho(Echo("La dernière fréquence est restée muette",
            "Chapitre 3 — Elias n'a pas trouvé la bonne fréquence à temps.",
            "Celui ou celle qui émettait depuis l'extérieur n'a jamais su qu'on l'avait cherché.", false));
    }
    if (etat.aDrapeau("signal_coupe")) {
        etat.ajouterEcho(Echo("La dernière fréquence est restée muette",
            "Chapitre 3 — Elias a coupé l'émetteur au lieu de répondre.",
            "Celui ou celle qui émettait depuis l'extérieur n'a jamais su qu'on l'avait entendu.", false));
    }

    string fin;
    if (etat.aDrapeau("final_diffuser")) {
        if (signalVivant && etat.aDrapeau("carnet_lu") && secrets >= 4 && survivants == 5)
            fin = "frequence";
        else if (carnet && secrets >= 3)
            fin = "verite";
        else
            fin = "mensonge";
    } else if (etat.aDrapeau("final_detruire")) {
        fin = "silence";
    } else {
        fin = "mensonge";
    }
    etat.ajouterDrapeau("fin_" + fin);

    Console::titre("FIN — " + string(
        fin == "frequence" ? "LA DERNIÈRE FRÉQUENCE" :
        fin == "verite"    ? "LA VÉRITÉ" :
        fin == "silence"   ? "LE SILENCE" : "LE MENSONGE"));

    vector<string> disparus;
    const string mortels[3] = { "Adam", "Maya", "Elias" };
    for (int i = 0; i < 3; i++)
        if (etat.aDrapeau("mort_" + mortels[i])) disparus.push_back(mortels[i]);
    string nomsDisparus;
    for (size_t i = 0; i < disparus.size(); i++) {
        if (i > 0) nomsDisparus += (i == disparus.size() - 1) ? " et " : ", ";
        nomsDisparus += disparus[i];
    }

    if (fin == "frequence") {
        Console::ecrireLent(
            "6h31. Le dernier curseur arrive en butée.\n\n"
            "Pendant quarante minutes, la Station 17 a parlé pour eux. La séance 06. Les 47 "
            "secondes. La porte qui se referme à 23h47. Les trois coups que personne n'a voulu "
            "entendre. Puis leurs voix de cette nuit, leurs aveux, un par un. Il n'y a plus "
            "rien de caché. Plus rien à protéger.\n\n"
            "La bande arrive au bout. Un claquement. Puis le souffle des haut-parleurs, ce "
            "souffle qu'Iris appelait autrefois la respiration des murs.");
        Console::pause();
        Console::ecrireLent(
            "Sur le récepteur, l'aiguille se met à trembler. Le canal qu'Elias a trouvé cette "
            "nuit s'allume tout seul. Une porteuse, très faible, qui vient de loin. Puis une "
            "voix. Pas un enregistrement : derrière elle, on entend le vent. Le même vent qui "
            "secoue l'antenne au-dessus de leurs têtes.\n\n"
            "« Je vous ai entendus. Tous les cinq. Toute la nuit. »\n\n"
            "Sam porte la main à sa bouche. Adam recule d'un pas, comme si la console allait "
            "le brûler. Maya monte le volume sans s'en rendre compte. Elias, lui, ne cherche "
            "plus d'explication. Personne ne prononce son nom. Personne n'ose.");
        Console::pause();
        Console::ecrireLent(
            "« Il y a trois ans, j'ai frappé à cette porte jusqu'à ne plus sentir mes mains. "
            "Puis j'ai trouvé la trappe. Quand je suis sortie, vous parliez de moi au passé. "
            "Alors je suis partie. Je voulais disparaître pour de bon. »\n\n"
            "Un silence. Le vent.\n\n"
            "« Je ne voulais pas que vous vous souveniez de moi. Je voulais que vous vous "
            "souveniez de vous. De ce que vous avez fait cette nuit-là. Et ce soir, vous avez "
            "tout dit. Tous les cinq. C'est tout ce que j'attendais. »\n\n"
            "« Iris... » souffle Nora.\n\n"
            "Mais le canal s'est déjà refermé.");
        Console::pause();
        Console::ecrireLent(
            "Ils sortent ensemble, à 6h40. Pour la première fois depuis trois ans, personne ne "
            "marche devant, personne ne reste derrière. Le parking est blanc de givre.\n\n"
            "Sur le capot de la voiture de Nora, quelqu'un a posé une cassette. Pas de timbre, "
            "pas d'expéditeur. Sur l'étiquette, écrit à la main : SESSION 08.\n\n"
            "Iris est vivante. Ou elle a laissé derrière elle le dernier enregistrement "
            "parfait. Ils ne le sauront peut-être jamais.\n\n"
            "Mais ce matin, ils rentrent ensemble. Et la fréquence reste ouverte.");
    } else if (fin == "verite") {
        string absents = disparus.empty() ? string("")
            : "\n\nIls devraient être cinq dans cette pièce. Ils ne sont que "
              + to_string(5 - disparus.size()) + ". " + nomsDisparus
              + (disparus.size() > 1 ? " ne l'entendront jamais." : " ne l'entendra jamais.");
        Console::ecrireLent(
            "6h31. La diffusion se termine.\n\n"
            "Pendant quarante minutes, la Station 17 a tout dit, sur toutes les fréquences. "
            "Les séances. La porte. Les 47 secondes. Le carnet d'Iris. Et leurs voix de "
            "cette nuit, qui avouent enfin. Sur la console, le voyant ÉMISSION s'éteint. "
            "Dans la salle de contrôle, personne ne bouge." + absents);
        Console::pause();
        Console::ecrireLent(
            "Les téléphones se mettent à vibrer, les uns après les autres. Des numéros "
            "inconnus. Des journalistes. D'anciens professeurs. Et la mère d'Iris, qui "
            "n'avait plus appelé aucun d'eux depuis trois ans. Quelqu'un a enregistré la "
            "diffusion. Elle tourne déjà partout.\n\n"
            "À midi, l'enquête est rouverte. Le dossier « disparition accidentelle » change "
            "de nom. Cette fois, il y aura des questions. Et ils devront répondre, chacun "
            "pour sa part de la nuit.");
        Console::pause();
        Console::ecrireLent(
            "Nora remet le carnet d'Iris aux enquêteurs. Ils fouillent le passage B-7, la "
            "forêt, les registres des gares. Ils trouvent une seule trace : un billet de car, "
            "acheté le lendemain de la disparition, à quarante kilomètres de la station. "
            "Payé en liquide. Sans nom.\n\n"
            "Ce n'est pas une fin heureuse. Personne ne leur pardonne, et ils ne se pardonnent "
            "pas non plus. Mais pour la première fois depuis trois ans, ils dorment la nuit.\n\n"
            "Et parfois, tard, quand une radio grésille entre deux stations, Nora croit "
            "entendre quelqu'un rire trop fort et chanter faux. Elle ne change jamais de "
            "fréquence.");
    } else if (fin == "silence") {
        string absents = disparus.empty() ? string("")
            : "\n\n" + string(disparus.size() > 1 ? "Les corps de " : "Le corps de ") + nomsDisparus
              + (disparus.size() > 1 ? " restent" : " reste")
              + " à la Station 17. Il faudra expliquer. Ils inventeront quelque chose. "
              "Ils savent faire.";
        Console::ecrireLent(
            "6h31. Dans la cour, les bandes brûlent dans un vieux bidon, une à une.\n\n"
            "La séance 01. La séance 06. Les 47 secondes. La Session 07, avec tout ce qu'ils "
            "ont avoué cette nuit. Le ruban magnétique se tord dans les flammes, comme s'il "
            "essayait encore de parler. Une odeur de plastique brûlé monte dans le jour gris. "
            "Personne ne dit rien. Il n'y a plus rien à dire." + absents);
        Console::pause();
        Console::ecrireLent(
            "Ils repartent chacun dans leur voiture. Pas d'au revoir. Pas un regard.\n\n"
            "Dans le rétroviseur, la Station 17 rapetisse, puis disparaît derrière les "
            "arbres. Le passé est enterré une deuxième fois. Et cette fois, ils l'ont "
            "enterré eux-mêmes, de leurs propres mains.\n\n"
            "Les semaines passent. Ils ne s'appellent plus. Chacun essaie d'oublier, de son "
            "côté. Presque tous y arrivent.");
        Console::pause();
        Console::ecrireLent(
            "Puis, une nuit de mars, à 23h47 précises, le téléphone de Nora sonne. Numéro "
            "masqué. Elle décroche. Rien. Un souffle, très long. Le souffle des haut-parleurs "
            "de la station.\n\n"
            "Puis trois coups.\n\n"
            "Toc. Toc. Toc.\n\n"
            "Le feu brûle les bandes. Il ne brûle pas les échos.");
    } else {
        string debutFin;
        if (etat.aDrapeau("final_diffuser"))
            debutFin =
                "6h31. La diffusion se termine. Mais sans preuve solide et sans assez "
                "d'aveux, ce ne sont que des voix découpées, des bruits, des accusations. Au "
                "matin, sur les forums, on parle d'un canular. D'un montage. D'étudiants qui "
                "veulent faire parler d'eux.\n\n"
                "Les gendarmes arrivent à 7h. Quand ils posent leurs questions, personne n'ose "
                "dire autre chose que ce qu'on attend d'eux. Un accident. Des souvenirs confus.";
        else
            debutFin =
                "6h31. Les gendarmes arrivent à 7h, alertés par la diffusion de la nuit. Nora "
                "parle la première. Sa voix ne tremble pas. Un vieux bâtiment, une tempête, un "
                "court-circuit. Des amis revenus sur les lieux d'un drame, et des souvenirs "
                "qui se mélangent.\n\n"
                "Les autres hochent la tête. Ils ont déjà fait ça une fois. Ils savent faire.";
        if (!disparus.empty())
            debutFin += "\n\nOn parlera aussi de " + nomsDisparus + ". Une chute, la tempête, "
                        "un accident de plus. Le rapport tiendra en trois lignes.";
        Console::ecrireLent(debutFin);
        Console::pause();
        Console::ecrireLent(
            "Le rapport est signé à midi : « Aucun élément nouveau. » Le dossier d'Iris "
            "retourne dans son carton, sous celui de la Station 17.\n\n"
            "Ils ont une histoire à raconter, maintenant. Ils la raconteront si souvent "
            "qu'ils finiront par y croire. C'est comme ça qu'on oublie : en répétant.");
        Console::pause();
        Console::ecrireLent(
            "Un an plus tard, une entreprise rachète la Station 17 pour la démolir. Le jour "
            "où les pelleteuses arrivent, la vieille antenne grésille une dernière fois. Sur "
            "toutes les radios de la vallée, pendant quatre secondes, une voix de jeune "
            "femme :\n\n"
            "« Vous avez tous oublié quelque chose. »\n\n"
            "Puis le mât tombe. La Station 17 retombe dans le silence.\n\n"
            "Mais le silence n'oublie rien.");
    }
}

void GestionnaireHistoire::annoncerFin(const EtatPartie& etat) const {
    if (etat.aDrapeau("fin_frequence")) {
        string etoiles(78, '*');
        cout << '\n';
        Console::couleur(Console::ROUGE);
        cout << etoiles << '\n' << etoiles << '\n';
        Console::couleur(Console::BLANC);
        cout << R"(
              ___ ___ _  _      ___   _   ___ _  _ ___ ___
             | __|_ _| \| |    / __| /_\ / __| || | __| __|
             | _| | || .` |   | (__ / _ \ (__| __ | _|| _|
             |_| |___|_|\_|    \___/_/ \_\___|_||_|___|___|

)";
        Console::couleur(Console::ROUGE);
        cout << "                    ♦ ♦ ♦   FIN CACHÉE DÉBLOQUÉE   ♦ ♦ ♦\n\n";
        Console::couleur(Console::BLANC);
        cout << "                         LA DERNIÈRE FRÉQUENCE\n\n";
        Console::couleur(Console::ROUGE);
        cout << etoiles << '\n' << etoiles << '\n';
        Console::couleur(Console::NORMAL);
        Console::son(true);
        Console::son(false);
        Console::son(false);
        cout << '\n';
        Console::ecrireLent(
            "Vous avez tout fait éclater au grand jour, gardé tout le monde en vie et laissé la "
            "fréquence ouverte. Ce soir, quelqu'un vous a répondu.\n\n"
            "Fin 4 sur 4 : la plus difficile à trouver.");
    } else {
        string nom = "LE MENSONGE";
        if (etat.aDrapeau("fin_verite")) nom = "LA VÉRITÉ";
        else if (etat.aDrapeau("fin_silence")) nom = "LE SILENCE";
        cout << '\n';
        Console::separateur();
        Console::couleur(Console::BLANC);
        Console::ecrire("  Fin débloquée : " + nom + "   (une des 3 fins communes)");
        Console::couleur(Console::GRIS);
        Console::ecrire("  Il existe aussi une fin cachée. Rejouez pour la trouver.");
        Console::couleur(Console::NORMAL);
        Console::separateur();
    }
    Console::pause();
}

void GestionnaireHistoire::dernierEcho(EtatPartie& etat) const {
    Personnage* elias = etat.trouverPersonnage("Elias");
    if (elias == nullptr || !elias->estVivant()) return;
    if (!etat.aDrapeau("elias_nie") || !etat.aDrapeau("signal_coupe")) return;
    if (etat.aDrapeau("final_diffuser")) return;

    Console::titre("UN DERNIER ÉCHO — TROIS SEMAINES PLUS TARD");
    Console::ecrireLent(
        "Trois semaines après cette nuit, Elias retourne seul à la Station 17. Il n'a "
        "prévenu personne. Il veut prouver, une bonne fois pour toutes, que tout s'explique : "
        "que la bande était truquée, que le signal n'était qu'un relais oublié, qu'il n'y "
        "avait personne au bout de la fréquence.\n\n"
        "Il coupe la chaîne du portail. Il traverse le hall, le couloir B, la chambre d'écho. "
        "Il soulève le panneau du sol et descend dans le passage B-7, une lampe entre les "
        "dents. Il cherche le relais. La preuve.\n\n"
        "Il ne remarque pas que la tempête a fendu le plafond du passage.");
    Console::pause();
    Console::couleur(Console::ROUGE);
    Console::son(true);
    Console::ecrireLent(
        "On le retrouve onze jours plus tard, sous les gravats, à mi-chemin de la sortie. "
        "Dans sa main, il serre un petit émetteur à piles. Les piles sont neuves.\n\n"
        "Il avait trouvé ce qu'il cherchait. Il est mort avant de pouvoir dire si cela lui "
        "donnait raison.");
    Console::ecrire("\n   >> Elias est mort.");
    Console::couleur(Console::NORMAL);
    elias->mourir();
    etat.ajouterDrapeau("mort_Elias");
    etat.ajouterEcho(Echo("Elias est mort, trois semaines après la fin",
        "Elias a tout de suite juré que la bande était truquée. Quand une voix est passée sur "
        "la fréquence, il a coupé l'émetteur plutôt que de répondre. Et au matin, personne "
        "n'a diffusé la vérité : rien, jamais, ne lui a prouvé qu'il s'était trompé. Alors il "
        "est retourné le prouver lui-même, seul.",
        "Le passage B-7 s'est effondré sur lui. Il tenait dans sa main la preuve qu'il "
        "cherchait, sans savoir si elle lui donnait raison ou tort.",
        true,
        "Certaines personnes préfèrent risquer leur vie plutôt que d'admettre qu'elles se "
        "sont trompées. Combien de fois avez-vous défendu une explication simplement parce "
        "qu'elle était la vôtre ? Et qu'est-ce que ça vous a coûté ?"));
    Console::pause();
}

void GestionnaireHistoire::raconterEpilogue(EtatPartie& etat) const {
    this->annoncerFin(etat);
    Console::titre("CHAPITRE BONUS — LES ÉCHOS");
    Console::ecrireLent(
        "Chaque décision laisse une trace. Certaines s'effacent. D'autres reviennent, "
        "des heures plus tard, au pire moment.\n\nVoici où vos décisions ont mené.");
    Console::pause();
    this->dernierEcho(etat);

    const vector<Echo>& echos = etat.echos;
    if (echos.empty()) {
        Console::ecrireLent("Aucune de vos décisions n'a eu de conséquence grave. "
                            "Chance... ou sagesse ?");
    }
    for (size_t i = 0; i < echos.size(); i++) {
        const Echo& e = echos[i];
        Console::separateur();
        if (e.estMortel()) {
            Console::couleur(Console::ROUGE);
            Console::ecrire("[ MORT ]  " + e.titre + "\n");
            Console::couleur(Console::NORMAL);
            Console::ecrireLent(e.origine);
            cout << '\n';
            Console::ecrireLent(e.consequence);
            if (!e.morale.empty()) {
                cout << '\n';
                Console::couleur(Console::BLANC);
                Console::ecrireLent(e.morale);
                Console::couleur(Console::NORMAL);
            }
        } else {
            Console::ecrire("[ ÉCHO ]  " + e.titre + "\n");
            Console::ecrire("CE QUI L'A DÉCLENCHÉ");
            Console::ecrireLent(e.origine);
            cout << '\n';
            Console::ecrire("CE QUI S'EST PASSÉ");
            Console::ecrireLent(e.consequence);
        }
        Console::pause();
    }

    Console::titre("LE SORT DE CHACUN");
    for (PersonnageJouable* p : etat.listerJouables()) {
        string ligne = p->nom + " — " + (p->estVivant() ? p->accorder("vivant", "vivante")
                                                                   : p->accorder("mort", "morte"));
        ligne += p->estSecretRevele() ? ", secret révélé" : ", secret gardé";
        Console::ecrire("  " + ligne);
    }
    cout << '\n';
    if (etat.aDrapeau("fin_frequence"))
        Console::ecrire("  Iris — a répondu. Peut-être.");
    else
        Console::ecrire("  Iris — toujours disparue.");
    cout << '\n';
    Console::ecrire("Secrets révélés : " + to_string(etat.compterSecretsRevelees()) + " / 5");
}

void GestionnaireHistoire::raconterPrologue() const {
    Console::titre("PROLOGUE — LE PROJET ECHO PROTOCOL");
    Console::ecrireLent(
        "Il y a trois ans, ils étaient six. Nora, Adam, Maya, Elias, Sam et Iris étaient en "
        "dernière année d'une école d'ingénieurs du son, et inséparables depuis la première semaine.\n\n"
        "Pour leur projet de fin d'études, Iris a proposé une idée qui a fait sourire les "
        "professeurs : l'Echo Protocol. Selon elle, une station de radio garde une trace de tout "
        "ce qu'elle a diffusé. Les murs, les câbles, les vieilles bandes : tout vibrerait encore, "
        "très faiblement, comme un écho. Avec le bon matériel et assez de patience, on pourrait "
        "réécouter le passé.\n\n"
        "Personne n'y croyait vraiment. Mais Iris avait trouvé le lieu parfait : la Station 17, "
        "une ancienne radio régionale abandonnée au milieu de la forêt, dont le propriétaire "
        "acceptait de leur prêter les clés. Et Iris savait convaincre.");
    Console::pause();

    Console::titre("PROLOGUE — LES SÉANCES");
    Console::ecrireLent(
        "Pendant six semaines, le groupe a passé ses week-ends à la station. Chacun avait son "
        "rôle. Maya s'occupait du matériel et du montage. Adam, le plus responsable, gérait la "
        "sécurité du bâtiment. Elias, le sceptique, vérifiait chaque mesure pour prouver qu'il "
        "n'y avait rien à entendre. Nora prenait des notes sur tout. Sam, discrète, écoutait des "
        "heures de souffle sans dire un mot. Et Iris passait ses nuits dans sa cabine, au fond de "
        "l'aile B, à chercher son écho.\n\n"
        "Ils enregistraient tout : six séances, numérotées de 01 à 06. Vers la fin, Iris a "
        "commencé à dire qu'elle entendait quelque chose dans les bandes. Qu'elle avait peur pour "
        "la station. Les autres ont pensé qu'elle était fatiguée.\n\n"
        "Peut-être qu'elle l'était.");
    Console::pause();

    Console::titre("PROLOGUE — LA SÉANCE 06");
    Console::ecrireLent(
        "La sixième séance devait être la dernière : une nuit d'enregistrement complète, du "
        "soir jusqu'à l'aube.\n\n"
        "Cette nuit-là, il y a eu une tempête. Vers minuit, une surcharge électrique a traversé "
        "la station. Les lumières ont sauté, une alarme s'est déclenchée, et dans la panique tout "
        "le monde est sorti sous la pluie.\n\n"
        "D'après le rapport officiel, à 23h30, les six amis avaient tous quitté le bâtiment. Mais "
        "quand ils se sont comptés sur le parking, ils n'étaient que cinq. Ils ont pensé qu'Iris "
        "était partie à pied, comme elle le faisait parfois. Ils sont rentrés chez eux.\n\n"
        "Iris n'est jamais rentrée chez elle.");
    Console::pause();

    Console::titre("PROLOGUE — TROIS ANS DE SILENCE");
    Console::ecrireLent(
        "Les recherches ont duré trois semaines. Des chiens, un hélicoptère, des bénévoles dans "
        "toute la forêt. On n'a retrouvé que la voiture d'Iris, toujours garée devant la station.\n\n"
        "L'enquête a conclu à une disparition inquiétante : Iris se serait perdue dans la forêt "
        "pendant la tempête. Les journaux ont parlé d'un accident. En ville, certains ont parlé "
        "d'autre chose. On a dit qu'Adam s'était disputé avec elle ce soir-là. On a dit que le "
        "groupe cachait quelque chose.\n\n"
        "Les cinq survivants ont signé la même déclaration, presque mot pour mot. Puis ils ont "
        "arrêté de se parler. Chacun a refait sa vie de son côté, en évitant les autres, en "
        "évitant d'y penser. Chacun croit savoir ce qui est arrivé à Iris. Aucun ne l'a jamais "
        "dit à voix haute.");
    Console::pause();

    Console::titre("PROLOGUE — L'INVITATION");
    Console::ecrireLent(
        "Ce matin, trois ans jour pour jour après la séance 06, chacun des cinq a trouvé une "
        "cassette dans sa boîte aux lettres. Pas de timbre, pas d'expéditeur. Sur l'étiquette, "
        "écrit à la main : SESSION 07.\n\n"
        "On y entend leurs propres voix, enregistrées la dernière nuit. Puis un long silence. "
        "Puis la voix d'Iris, claire, comme si elle était dans la pièce :\n\n"
        "« Vous avez tous oublié quelque chose. Mais aucun de vous n'a oublié la même chose. "
        "Station 17. Ce soir. 20 heures. »\n\n"
        "Ce soir, ils y retournent. Vous allez les incarner, chacun à leur tour.");
    Console::pause();
}

void GestionnaireHistoire::resumerChapitre(int numero, EtatPartie& etat, int debut) const {
    string texte;
    if (numero == 1) {
        texte = "Les cinq sont revenus à la Station 17, trois ans jour pour jour après la disparition "
                "d'Iris. Quelqu'un les attendait : chaque pièce leur renvoyait un morceau de la "
                "dernière nuit. Une cassette dans le hall, un fichier dans la salle de contrôle, une "
                "photo dans le local d'urgence. Puis la station a diffusé leurs voix, et un message : "
                "« Elle n'a jamais été seule. »";
        if (etat.aDrapeau("nora_cache_cassette")) texte += " Nora garde la cassette de l'accueil pour elle.";
        if (etat.aDrapeau("maya_supprime")) texte += " Maya a supprimé le fichier SESSION_06_FINAL.";
        if (etat.aDrapeau("maya_copie")) texte += " Maya en garde une copie secrète.";
        if (etat.aDrapeau("adam_avoue")) texte += " Adam a avoué avoir activé l'isolement de l'aile B cette nuit-là.";
        if (etat.aDrapeau("adam_cache")) texte += " Adam a caché la photo trouvée au local d'urgence.";
        if (etat.aDrapeau("final_depart")) texte += " La porte d'entrée est verrouillée de l'extérieur : ils sont enfermés.";
        if (etat.aDrapeau("ch1_issue_enquete")) texte += " Le groupe a décidé d'enquêter, et tout mène à l'aile B.";
        if (etat.aDrapeau("ch1_issue_confrontation")) texte += " Le groupe a confronté ses souvenirs : rien ne concorde.";
        if (etat.aDrapeau("ch1_issue_accusation")) texte += " Le groupe s'est retourné contre Adam.";
    } else if (numero == 2) {
        texte = "Dans les cabines d'écoute, chacun a entendu la séance 06 de sa propre voix. Maya a "
                "compris que c'est elle qui avait coupé 47 secondes de l'archive. Elias a réentendu "
                "Iris le prévenir d'un danger. Sam s'est souvenue des trois coups.";
        if (etat.aDrapeau("maya_avoue")) texte += " Maya a avoué son montage au groupe.";
        if (etat.aDrapeau("passage_restaure")) texte += " Grâce à sa copie, elle a restauré les 47 secondes : on y entend les avertissements d'Iris.";
        if (etat.aDrapeau("maya_efface")) texte += " Maya a effacé toutes les traces de son montage.";
        if (etat.aDrapeau("elias_avoue")) texte += " Elias a admis devant Sam qu'Iris l'avait prévenu.";
        if (etat.aDrapeau("elias_nie")) texte += " Elias affirme que sa bande est truquée.";
        if (etat.aDrapeau("sam_avoue")) texte += " Sam a dit à Adam qu'elle avait entendu Iris frapper, après la fermeture de l'aile B.";
        if (etat.aDrapeau("sam_tait")) texte += " Sam a encore gardé le silence.";
        if (etat.aDrapeau("trappe_trouvee")) texte += " Sous la chambre d'écho, Sam a trouvé une trappe, B-7, ouverte de l'intérieur.";
    } else if (numero == 3) {
        texte = "Le groupe a tenté de reconstituer les 47 secondes de la dernière nuit. Adam s'est "
                "retrouvé devant le levier de l'aile B, celui qu'il avait baissé il y a trois ans. "
                "Au pupitre radio, à 23h47 précises, Elias a cherché la source d'un signal venu de "
                "l'extérieur.";
        if (etat.aDrapeau("nora_avoue")) texte += " Nora a avoué avoir réécrit la chronologie officielle.";
        if (etat.aDrapeau("nora_accuse_maya")) texte += " Nora a accusé Maya d'avoir saboté les preuves : le groupe se divise.";
        if (etat.aDrapeau("reconstitution")) texte += " La reconstitution est claire : à 23h47, l'aile B a été scellée avec Iris à l'intérieur.";
        if (etat.aDrapeau("adam_force")) texte += " Adam a forcé le levier : la porte de l'aile B est entrouverte, son mécanisme est abîmé.";
        if (etat.aDrapeau("adam_attend")) texte += " Adam a attendu que Maya examine le mécanisme de la porte.";
        if (etat.aDrapeau("signal_repondu")) texte += " Elias a répondu au signal. On lui a répondu par trois coups.";
        if (etat.aDrapeau("signal_coupe")) texte += " Elias a coupé l'émetteur.";
        if (etat.aDrapeau("signal_enregistre")) texte += " Elias a enregistré le signal : on y entend quelqu'un respirer.";
        if (etat.aDrapeau("signal_perdu")) texte += " Elias n'a pas trouvé la fréquence : le signal est perdu.";
    } else {
        texte = "Après minuit, le groupe a franchi la porte d'acier et il est entré dans l'aile B, "
                "là où l'enquête n'était jamais allée.";
        if (etat.aDrapeau("mort_Adam")) texte += " Adam est mort sous la porte d'acier.";
        if (etat.aDrapeau("mort_Maya")) texte += " Maya est morte devant le tableau électrique.";
        if (!etat.aDrapeau("mort_Adam") && !etat.aDrapeau("mort_Maya")) texte += " Ils en sont sortis tous les cinq.";
        if (etat.aDrapeau("carnet_lu")) texte += " Dans la cabine d'Iris, Nora a lu son carnet à voix haute : Iris est sortie vivante par la trappe, à 23h52, et personne n'est venu la chercher.";
        if (etat.aDrapeau("carnet_garde")) texte += " Nora a trouvé le carnet d'Iris et l'a gardé pour elle.";
        if (etat.aDrapeau("carnet_brule")) texte += " Nora a brûlé le carnet d'Iris.";
        if (etat.aDrapeau("coffret_ferme")) texte += " Le coffret d'Iris est resté fermé.";
    }

    Console::titre("CE QUI S'EST PASSÉ — CHAPITRE " + to_string(numero));
    Console::ecrireLent(texte);
    cout << '\n';
    Console::couleur(Console::BLANC);
    Console::ecrire("Vos décisions dans ce chapitre :");
    Console::couleur(Console::NORMAL);
    etat.afficherDecisionsDepuis(debut);
    cout << '\n';
    Console::couleur(Console::BLANC);
    Console::ecrire("Où en est l'enquête :");
    Console::couleur(Console::NORMAL);
    Console::ecrire("  Indices trouvés : " + to_string(etat.compterIndices()) + " / "
                    + to_string(this->NOMBRE_INDICES));
    Console::ecrire("  Secrets révélés : " + to_string(etat.compterSecretsRevelees()) + " / 5");
    Console::ecrire("  Personnages en vie : " + to_string(etat.compterSurvivants()) + " / 5");
    Console::ecrire("  Lieux découverts : " + to_string(etat.compterLieuxDecouverts()));
}
