#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Personnage.h"
#include "PersonnageJouable.h"
#include "Relation.h"
#include "Inventaire.h"
#include "Historique.h"
#include "Echo.h"
#include "Lieu.h"
using namespace std;

class EtatPartie {
    friend class GestionnaireHistoire;

private:
    vector<Personnage*> personnages;
    vector<Relation> relations;
    Inventaire inventaire;
    Historique historique;
    vector<string> drapeaux;
    vector<Echo> echos;
    vector<Lieu*> lieuxDecouverts;
    Lieu* lieuActuel;
    string personnageActuel;

public:
    EtatPartie();
    ~EtatPartie();
    EtatPartie(const EtatPartie&) = delete;
    EtatPartie& operator=(const EtatPartie&) = delete;

    void reinitialiser();

    void ajouterPersonnage(Personnage*);
    Personnage* trouverPersonnage(const string&) const;
    PersonnageJouable* trouverJouable(const string&) const;
    void afficherPersonnages() const;

    void ajouterRelation(const string&, const string&, int);
    int confianceEntre(const string&, const string&) const;
    void modifierRelation(const string&, const string&, int);
    void afficherRelations() const;
    void afficherRelationsDe(const string&) const;
    void afficherRelationsActuelles() const;
    int calculerConfianceMoyenne(const string&) const;
    string avisDesAutres(const string&) const;

    void ajouterDrapeau(const string&);
    bool aDrapeau(const string&) const;

    void entrerDans(Lieu*);
    void quitterLieu();
    bool estDansLieu(Lieu*) const;
    bool aDecouvert(Lieu*) const;
    void ajouterLieuDecouvert(Lieu*);
    int compterLieuxDecouverts() const;
    void afficherLieux() const;
    void incarner(const string&);

    void ajouterEcho(const Echo&);

    int compterSecretsRevelees() const;
    int compterSurvivants() const;
    vector<PersonnageJouable*> listerJouables() const;

    void ajouterIndice(const Indice&);
    bool possedeIndice(const string&) const;
    int compterIndices() const;
    void afficherIndices() const;
    void afficherResumeIndices() const;

    void commencerChapitre(int, const string&);
    void noterDecision(const string&, const string&, const string&);
    int compterDecisions() const;
    void afficherDecisionsDepuis(int) const;
    void afficherBilanDecisions() const;
};
